class REDEN_VariantButtonCallback
{
	protected REDEN_VehicleVariantComponent m_Component;
	protected REDEN_VariantDialogUI m_Menu;
	protected int m_iIndex;

	void REDEN_VariantButtonCallback(REDEN_VehicleVariantComponent comp, REDEN_VariantDialogUI menu, int index)
	{
		m_Component = comp;
		m_Menu = menu;
		m_iIndex = index;
	}

	void OnClick()
	{
		if (!m_Component)
		{
			Print("No component exists to get vehicle from", LogLevel.ERROR);
			return;
		}

		IEntity vehicle = m_Component.GetOwner();
		if (!vehicle)
		{
			Print("No entity exists as owner of component", LogLevel.ERROR);
			return;		
		}

		RplId vehicleId = Replication.FindItemId(vehicle);

		SCR_PlayerController pc = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		if (!pc)
		{
			Print("Unable to get SCR_PlayerController", LogLevel.ERROR);
			return;
		}

		IEntity player = pc.GetControlledEntity();
		if (!player)
		{
			Print("Unable to get controlled entity", LogLevel.ERROR);
			return;		
		}

		REDEN_PlayerVariantComponent playerComp =
			REDEN_PlayerVariantComponent.Cast(
				player.FindComponent(REDEN_PlayerVariantComponent)
			);

		if (!playerComp)
		{
			Print("Unable to find REDEN_PlayerVariantComponent on player entity", LogLevel.ERROR);
			return;		
		}

		playerComp.RequestVehicleSwap(vehicleId, m_iIndex);
		
		if (m_Menu)
			m_Menu.Close();
	}
}