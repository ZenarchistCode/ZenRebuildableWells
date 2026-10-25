modded class ActionTargets
{
	protected ref ZenWellActionTarget m_ZenWellTarget;

	override void Clear()
	{
		super.Clear();
		m_ZenWellTarget = null;
	}

	override protected array<int> SortResultsDistance(array<ref RaycastRVResult> results)
	{
		m_ZenWellTarget = ZenWellActionTarget.FindMapWellTarget(results, g_Game.GetCurrentCameraPosition(), g_Game.GetPlayer());
		return super.SortResultsDistance(results);
	}

	override private void StoreTarget(ActionTarget pActionTarget)
	{
		// Redirect only after vanilla has accepted the visible host. This also keeps
		// the grouped obstruction path (crowded areas) checking the real map geometry.
		if (m_ZenWellTarget && pActionTarget.GetObject() == m_ZenWellTarget.m_MapWell)
		{
			// Preserve the actual surface hit for native reach checks. The unchanged
			// holder model has component 0; 0.85 is vanilla's construction-target priority.
			ActionTarget wellTarget = new ActionTarget(m_ZenWellTarget.m_AttachmentHolder, null, 0, pActionTarget.GetCursorHitPos(), 0.85, pActionTarget.GetSurfaceName());
			super.StoreTarget(wellTarget);
			return;
		}

		super.StoreTarget(pActionTarget);
	}
}

class ZenWellActionTarget
{
	Object m_MapWell;
	Zen_RebuildableWell m_AttachmentHolder;

	static ZenWellActionTarget FindMapWellTarget(array<ref RaycastRVResult> results, vector rayStart, Object ignoredPlayer = null)
	{
		// Only redirect the nearest physical hit. Any intervening object, proxy or
		// terrain keeps the regular targeting and obstruction checks in control.
		RaycastRVResult nearestHit;
		float nearestDistance;
		foreach (RaycastRVResult hit : results)
		{
			if (!hit || (ignoredPlayer && (hit.obj == ignoredPlayer || hit.parent == ignoredPlayer)))
				continue;

			float distance = vector.DistanceSq(rayStart, hit.pos);
			if (!nearestHit || distance < nearestDistance)
			{
				nearestHit = hit;
				nearestDistance = distance;
			}
		}

		if (!nearestHit || !nearestHit.obj || nearestHit.parent || nearestHit.hierLevel != 0)
			return null;

		Object mapWell = nearestHit.obj;
		if (ItemBase.Cast(mapWell) || !mapWell.CanBeActionTarget())
			return null;

		string modelPath = mapWell.GetShapeName();
		modelPath.ToLower();
		modelPath.Replace("/", "\\");
		array<string> modelParts = {};
		modelPath.Split("\\", modelParts);
		if (modelParts.Count() == 0)
			return null;

		// Raw static models and scripted wells use different names across worlds.
		// Recognizing the well family is only a prefilter: a colocated holder is required.
		string modelName = modelParts[modelParts.Count() - 1];
		if (!mapWell.IsWell() && !modelName.Contains("well"))
			return null;

		// Ambiguous/coincident hits must not hide an unrelated obstruction.
		foreach (RaycastRVResult otherHit : results)
		{
			if (otherHit && (!ignoredPlayer || (otherHit.obj != ignoredPlayer && otherHit.parent != ignoredPlayer)) && otherHit.obj != mapWell && vector.DistanceSq(rayStart, otherHit.pos) <= nearestDistance + 0.0001)
				return null;
		}

		// The hook places its persistent attachment holder at the map well's origin.
		array<Object> nearbyObjects = {};
		g_Game.GetObjectsAtPosition3D(mapWell.GetPosition(), 0.25, nearbyObjects, null);
		Zen_RebuildableWell targetWell;
		foreach (Object nearby : nearbyObjects)
		{
			Zen_RebuildableWell well = Zen_RebuildableWell.Cast(nearby);
			if (!well || well.IsPendingDeletion() || well.GetHierarchyParent())
				continue;

			if (vector.DistanceSq(well.GetPosition(), mapWell.GetPosition()) > 0.0625)
				continue;

			if (targetWell)
				return null;

			targetWell = well;
		}

		if (!targetWell)
			return null;

		ZenWellActionTarget mapping = new ZenWellActionTarget();
		mapping.m_MapWell = mapWell;
		mapping.m_AttachmentHolder = targetWell;
		return mapping;
	}
}
