class REDEN_VehicleVariantUserAction : SCR_ScriptedUserAction
{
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
		{
			Print("PerformAction attempted for non player controller", LogLevel.WARNING);
			return;
		}

		// Only run for the local player
		if (pc.GetControlledEntity() != pUserEntity)
		{
			Print("PerformAction attempted for controlled entity that is not the user entity", LogLevel.WARNING);
			return;		
		}
	
		REDEN_VehicleVariantComponent comp = REDEN_VehicleVariantComponent.Cast(
			pOwnerEntity.FindComponent(REDEN_VehicleVariantComponent)
		);
	
		if (!comp)
		{
			Print("PerformAction attempted for vehicle that does not contain REDEN_VehicleVariantComponent", LogLevel.ERROR);
			return;		
		}

		MenuBase menu = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.REDEN_VariantLayout);
		if (!menu)
		{
			Print("Unable to open menu for REDEN_VariantLayout", LogLevel.ERROR);
			return;
		}
		
		REDEN_VariantDialogUI variantMenu = REDEN_VariantDialogUI.Cast(menu);
		if (!variantMenu)
		{
			Print("Unable to get REDEN_VariantDialogUI", LogLevel.ERROR);
			return;
		}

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
	
		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(owner))
			return false;
	
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		IEntity owner = GetOwner();
		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(owner))
		{
			outName = REDEN_VehicleVariantActionNames.VEHICLE_OCCUPIED_ACTION_NAME;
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
