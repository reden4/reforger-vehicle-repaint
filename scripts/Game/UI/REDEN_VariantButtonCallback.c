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
		if (m_Component)
			m_Component.RequestVariantSwap(m_iIndex);

		if (m_Menu)
			m_Menu.Close();
	}
}
