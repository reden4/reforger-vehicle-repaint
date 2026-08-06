class REDEN_VariantDialogUI : MenuBase
{
	protected static const string TEXT_TITLE = "TextTitle";
	protected static const string BUTTON_CLOSE = "ButtonClose";
	protected static const string BUTTON_CHANGE = "ButtonChange";
	protected static const string VEHICLE_VARIANT_VERTICAL_WIDGET_PATH = "OverlayWindow.SelectionOverlay.VehicleVariantScroll.VehicleVariantVerticalLayout";
	protected static const string VEHICLE_NAME_TEXT_WIDGET = "VehicleName";
	REDEN_VehicleVariantComponent m_VehicleVariantComp;
	ref array<ref REDEN_VariantButtonCallback> m_aCallbacks = {};

	//------------------------------------------------------------------------------------------------
	protected override void OnMenuOpen()
	{
		Print("OnMenuOpen: menu/dialog opened!", LogLevel.NORMAL);

		Widget rootWidget = GetRootWidget();
		if (!rootWidget)
		{
			Print("Error in Vehicle Variant layout creation", LogLevel.ERROR);
			return;
		}

		// Close button

		SCR_ButtonTextComponent buttonClose = SCR_ButtonTextComponent.GetButtonText(BUTTON_CLOSE, rootWidget);
		if (buttonClose)
			buttonClose.m_OnClicked.Insert(Close);
		else
			Print("Button Close not found - won't be able to exit by button", LogLevel.WARNING);

		/*
			ESC/Start listener
		*/

		InputManager inputManager = GetGame().GetInputManager();
		if (inputManager)
		{
			// this is for the menu/dialog to close when pressing ESC
			// an alternative is to have a button with the SCR_NavigationButtonComponent component
			// and its Action Name field set to MenuBack - this would activate the button on ESC press
			inputManager.AddActionListener("MenuOpen", EActionTrigger.DOWN, Close);
			inputManager.AddActionListener("MenuBack", EActionTrigger.DOWN, Close);
#ifdef WORKBENCH // in Workbench, F10 is used because ESC closes the preview
			inputManager.AddActionListener("MenuOpenWB", EActionTrigger.DOWN, Close);
			inputManager.AddActionListener("MenuBackWB", EActionTrigger.DOWN, Close);
#endif // WORKBENCH
		}
		else if (!buttonClose)
		{
			Print("Auto-closing the menu that has no exit path", LogLevel.WARNING);
			Close();
			return;
		}

	}

	//------------------------------------------------------------------------------------------------
	protected override void OnMenuClose()
	{
		m_aCallbacks.Clear();
		// here we clean action listeners added above as the good practice wants it
		InputManager inputManager = GetGame().GetInputManager();
		if (inputManager)
		{
			inputManager.RemoveActionListener("MenuOpen", EActionTrigger.DOWN, Close);
			inputManager.RemoveActionListener("MenuBack", EActionTrigger.DOWN, Close);
#ifdef WORKBENCH
			inputManager.RemoveActionListener("MenuOpenWB", EActionTrigger.DOWN, Close);
			inputManager.RemoveActionListener("MenuBackWB", EActionTrigger.DOWN, Close);
#endif // WORKBENCH
		}
	}

	//------------------------------------------------------------------------------------------------
	void SetVehicleVariantComponent(REDEN_VehicleVariantComponent component)
	{
		m_VehicleVariantComp = component;

		Widget rootWidget = GetRootWidget();

		SetupVehicleNameTitle(component, rootWidget);

		VerticalLayoutWidget verticalLayoutWidget = VerticalLayoutWidget.Cast(rootWidget.FindWidget(VEHICLE_VARIANT_VERTICAL_WIDGET_PATH));

		array<ref REDEN_VariantEntry> variants = {};
		m_VehicleVariantComp.GetVariants(variants);

		int index = 0;

		foreach (REDEN_VariantEntry variant : variants)
		{
			Widget buttonTextImageWidget = GetGame().GetWorkspace().CreateWidgets("{94A71BCB7AC789C9}UI/layouts/WidgetLibrary/Buttons/REDEN_ButtonTextImage.layout", verticalLayoutWidget);
			TextWidget textWidget = TextWidget.Cast(buttonTextImageWidget.FindAnyWidget("Text"));

			textWidget.SetText(variant.m_sDisplayName);

			ImageWidget imageWidget = ImageWidget.Cast(buttonTextImageWidget.FindAnyWidget("Image0"));
			imageWidget.LoadImageTexture(0, variant.m_Image);

			SCR_ButtonBaseComponent buttonBaseComponent = SCR_ButtonBaseComponent.Cast(buttonTextImageWidget.FindHandler(SCR_ButtonBaseComponent));

			REDEN_VariantButtonCallback callback = new REDEN_VariantButtonCallback(m_VehicleVariantComp, this, index);

			//keep callback reference alive
			m_aCallbacks.Insert(callback);

			buttonBaseComponent.m_OnClicked.Insert(callback.OnClick);

			index++;
		}
	}

	//------------------------------------------------------------------------------------------------
	void SetupVehicleNameTitle(REDEN_VehicleVariantComponent component, Widget rootWidget)
	{
		TextWidget textWidget = TextWidget.Cast(rootWidget.FindAnyWidget(VEHICLE_NAME_TEXT_WIDGET));
		if (!textWidget)
		{
			Print("Vehicle Name TextWidget could not be found", LogLevel.WARNING);
			return;
		}

		textWidget.SetText("- " + component.m_sVehicleName);
		textWidget.SetVisible(true);
	}

}
