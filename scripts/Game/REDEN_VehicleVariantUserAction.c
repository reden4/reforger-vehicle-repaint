class REDEN_VehicleVariantUserAction : SCR_ScriptedUserAction
{
	bool m_bOccupied;
	bool m_bInventoryContainsItems;
	bool m_bHasCustomName;

	//------------------------------------------------------------------------------------------------
	override void Init(IEntity pOwnerEntity, GenericComponent pManagerComponent)
	{
		m_bHasCustomName = REDEN_VehicleVariantActionNames.HasCustomName(this);
	}

	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		PlayerController pc = GetGame().GetPlayerController();
		if (!pc)
			return;
	
		// Only run for the local player
		if (pc.GetControlledEntity() != pUserEntity)
			return;
	
		REDEN_VehicleVariantComponent comp = REDEN_VehicleVariantComponent.Cast(
			pOwnerEntity.FindComponent(REDEN_VehicleVariantComponent)
		);
	
		if (!comp)
			return;
	
		MenuBase menu = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.REDEN_VariantLayout);
		if (!menu)
			return;
	
		REDEN_VariantDialogUI variantMenu = REDEN_VariantDialogUI.Cast(menu);
		if (!variantMenu)
			return;
	
		variantMenu.SetVehicleVariantComponent(comp);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBeShownScript(IEntity user)
	{
		if (!super.CanBeShownScript(user))
			return false;

		IEntity owner = GetOwner();

		if (!REDEN_VehicleVariantUtils.IsNearRepaintStation(owner))
			return false;

		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		IEntity owner = GetOwner();

		if (!owner)
			return false;

		//Need to ensure there are no occupants before doing the swap
		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(owner))
		{
			m_bOccupied = true;
			return false;
		}

		m_bOccupied = false;

		//Need to ensure the vehicle inventory is empty before doing the swap
		if (!REDEN_VehicleVariantUtils.IsValidInventoryState(owner))
		{
			m_bInventoryContainsItems = true;
			return false;
		}

		m_bInventoryContainsItems = false;

		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		if (m_bOccupied)
		{
			outName = REDEN_VehicleVariantActionNames.VEHICLE_OCCUPIED_ACTION_NAME;
			return true;
		}

		if (m_bInventoryContainsItems)
		{
			outName = REDEN_VehicleVariantActionNames.VEHICLE_INVENTORY_NOT_EMPTY_ACTION_NAME;
			return true;
		}

		if (!m_bHasCustomName)
		{
			outName = REDEN_VehicleVariantActionNames.ACTION_NAME_DEFAULT;
			return true;
		}

		return false;
	}
}
