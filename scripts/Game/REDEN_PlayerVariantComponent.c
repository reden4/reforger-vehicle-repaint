class REDEN_PlayerVariantComponentClass : ScriptComponentClass {}

class REDEN_PlayerVariantComponent : ScriptComponent
{
	//------------------------------------------------------------------------------------------------
	void RequestVehicleSwap(RplId vehicleId, int variantIndex)
	{
		Rpc(RpcRequestVehicleSwap, vehicleId, variantIndex);
	}

	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RpcRequestVehicleSwap(RplId vehicleId, int variantIndex)
	{
		Print("RPC RECEIVED ON SERVER");

		Managed obj = Replication.FindItem(vehicleId);
		IEntity vehicle = IEntity.Cast(obj);

		if (!vehicle)
		{
			Print("Vehicle not found on server");
			return;
		}

		REDEN_VehicleVariantComponent comp =
			REDEN_VehicleVariantComponent.Cast(
				vehicle.FindComponent(REDEN_VehicleVariantComponent)
			);

		if (!comp)
			return;

		comp.DoSwap(variantIndex);
	}
}