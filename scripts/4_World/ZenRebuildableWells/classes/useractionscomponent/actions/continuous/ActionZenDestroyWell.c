class ActionZenDestroyWellCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.BASEBUILDING_CONSTRUCT_SLOW);
	}
}

class ActionZenDestroyWell: ActionContinuousBase
{
	void ActionZenDestroyWell()
	{
		m_CallbackClass = ActionZenDestroyWellCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_MINEROCK;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text = "#dismantle";
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem		= new CCINonRuined();
		m_ConditionTarget	= new CCTNone();
	}

	override bool CanBeUsedLeaning()
	{
		return false;
	}
	
	override bool CanBeUsedInFreelook()
	{
		return false;
	}
	
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (player.IsPlacingLocal() || player.IsPlacingServer())
			return false;
		
		if (player.GetBrokenLegs() == eBrokenLegs.BROKEN_LEGS)
			return false;

		Object obj = target.GetObject();
		if (!obj)
			return false;

		Zen_RebuiltWell rebuildableWell = Zen_RebuiltWell.Cast(obj);
		if (!rebuildableWell)
			return false;

		return true;
	}
	
	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!GetZenRebuildableWellsConfig().AllowDismantleWell)
		{
			// todo: notification to player.
			return;
		}

		Object obj = action_data.m_Target.GetObject();
		if (!obj)
			return;

		Zen_RebuiltWell rebuildableWell = Zen_RebuiltWell.Cast(obj);
		if (!rebuildableWell)
			return;

		vector pos = rebuildableWell.GetPosition();
		rebuildableWell.DeleteSafe();

		action_data.m_MainItem.SetHealth(0);

		Print("[ZenRebuildableWells] Player " + action_data.m_Player.GetIdentity().GetId() + " destroyed well @ " + pos);
	}
	
	override string GetSoundCategory(ActionData action_data)
    {
        return "Base_building";
    }
	
	override bool SetupAction(PlayerBase player, ActionTarget target, ItemBase item, out ActionData action_data, Param extra_data = NULL)
	{	
		if (super.SetupAction(player, target, item, action_data, extra_data))
		{
			ZenSetBuildingAnimation(item);
			return true;
		}
		
		return false;
	}

	protected void ZenSetBuildingAnimation(ItemBase item)
	{
		switch (item.Type())
		{
			case Pickaxe:
			case Shovel:
			case FarmingHoe:
			case FieldShovel:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DIG;
				break;
			case Pliers:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
				break;
			case SledgeHammer:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_MINEROCK;
				break;
			default:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_ASSEMBLE;
				break;
		}
	}
}