// A one-step construction recipe. The persistent result is Zen_RebuiltWell_Spawn,
// so this component needs no additional saved or synchronized construction state.
class ZenWellConstruction : ConstructionBase
{
	static const string ZEN_WELL_PART = "zen_well_pump";

	override protected typename GetDefaultPartInstanceTypename()
	{
		return ZenWellConstructionPart;
	}

	// The old map-well model has no construction-specific selections.
	override void GetConstructionPartsToBuild(string main_part_name, out array<ConstructionPart> construction_parts, ItemBase tool, out string real_constructionTarget, bool use_tool)
	{
		super.GetConstructionPartsToBuild("zen_well", construction_parts, tool, real_constructionTarget, use_tool);
	}

	override void GetConstructionPartsUnableToBuild(string actionComponentName, out array<ConstructionPart> constructionParts, ItemBase tool, out string realConstructionTarget, bool useTool)
	{
		super.GetConstructionPartsUnableToBuild("zen_well", constructionParts, tool, realConstructionTarget, useTool);
	}

	override void BuildPartServerEx(Man player, string part_name, int action_id)
	{
		if (part_name != ZEN_WELL_PART || IsPartConstructed(part_name) || m_EntityParent.IsPendingDeletion())
			return;

		// Create the result before consuming anything, preserving the old failure behavior.
		EntityAI rebuiltWell = EntityAI.Cast(g_Game.CreateObject(ZenRebuildableWellsConfig.WELL_SPAWNER_TYPE, vector.Zero));
		if (!rebuiltWell)
		{
			Error("Failed to spawn well " + ZenRebuildableWellsConfig.WELL_SPAWNER_TYPE);
			return;
		}

		rebuiltWell.SetPosition(m_EntityParent.GetPosition());
		rebuiltWell.SetOrientation(m_EntityParent.GetOrientation());
		rebuiltWell.Update();

		super.BuildPartServerEx(player, part_name, action_id);
		AddToConstructedParts(part_name);
		m_EntityParent.DeleteSafe();

		PlayerBase builder = PlayerBase.Cast(player);
		if (builder)
		{
			ItemBase tool = builder.GetItemInHands();
			if (tool)
				tool.AddHealth(GetZenRebuildableWellsConfig().DamageTool * -1.0);

			if (builder.GetIdentity())
				Print("[ZenRebuildableWells] Player " + builder.GetIdentity().GetId() + " rebuilt well @ " + rebuiltWell.GetPosition() + " - lifetime: " + rebuiltWell.GetLifetime());
		}
	}
}

class ZenWellConstructionPart : ConstructionPart
{
	override bool DamageToolOnBuild()
	{
		// Applied once by the component using the existing DamageTool setting.
		return false;
	}
}
