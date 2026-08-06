class REDEN_VehicleVariantActionNames
{
	const string VEHICLE_OCCUPIED_ACTION_NAME = "Repaint: Vehicle must be unoccupied";
	const string VEHICLE_INVENTORY_NOT_EMPTY_ACTION_NAME = "Repaint: Vehicle inventory must be empty";
	const string ACTION_NAME_DEFAULT = "Repaint Vehicle";

	static bool HasCustomName(SCR_ScriptedUserAction action)
	{
		UIInfo uiInfo = action.GetUIInfo();
		if (!uiInfo)
			return false;

		string name = uiInfo.GetName();
		if (!name)
			return false;

		return name.Trim().Length() > 0;
	}
}
