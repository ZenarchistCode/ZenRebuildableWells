class Zen_RebuildableWell extends ItemBase
{
	protected ref ZenWellConstruction m_ZenWellConstruction;

	// Keep the existing persistent ItemBase and attachment storage. Completing the
	// single native construction part replaces this object with the existing spawner.
	override protected ConstructionBasic CreateConstructionComponent()
	{
		m_ZenWellConstruction = new ZenWellConstruction(this);
		return m_ZenWellConstruction;
	}

	override ConstructionBasic GetConstructionBasic()
	{
		return m_ZenWellConstruction;
	}

	override void DeferredInit()
	{
		super.DeferredInit();

		if (g_Game.IsDedicatedServer())
		{
			SetScale(0.01);
			SetAllowDamage(false);

			// This object is the well-spawner. It should ALWAYS remain persistent. The reason it is a persistent entity
			// is so that the attached build items do not despawn, otherwise I'd have just made this a static scope=1 house object.
			SetLifetimeMax(316224000);
			SetLifetime(316224000);
			IncreaseLifetimeUp();

			// Remove any accidental duplicates on server startup
			array<Object> objects = new array<Object>;
			g_Game.GetObjectsAtPosition3D(GetPosition(), 1, objects, null);
			
			foreach (Object obj : objects)
			{
				if (obj == this)
					continue;

				Zen_RebuiltWell rebuiltWell = Zen_RebuiltWell.Cast(obj);
				if (rebuiltWell)
				{
					DeleteSafe();
					continue;
				}

				Zen_RebuiltWell_Spawn rebultWellSpawn = Zen_RebuiltWell_Spawn.Cast(obj);
				if (rebultWellSpawn)
				{
					DeleteSafe();
					continue;
				}

				Zen_RebuildableWell duplicateWell = Zen_RebuildableWell.Cast(obj);
				if (!duplicateWell)
					continue;

				// Prioritize keeping any well which already has attachments on it
				if (duplicateWell.IsEmpty())
				{
					duplicateWell.DeleteSafe();
				}
				else 
				{
					DeleteSafe();
				}
			}
		}
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool IsTakeable()
	{
		return false;
	}

}
