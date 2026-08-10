class REDEN_PlayerVariantComponentClass : ScriptComponentClass {}

enum REDEN_VehicleSwapResult
{
	SUCCESS,
	INVENTORY_NOT_EMPTY,
	VEHICLE_OCCUPIED,
	VEHICLE_HAS_SUPPLIES
}

class REDEN_PlayerVariantComponent : ScriptComponent
{
	protected static const ResourceName HINT_INV_NOT_EMPTY = "{C7F14938A1857F4E}Configs/REDEN_Hint_VehicleInventoryNotEmpty.conf";

	protected static const ResourceName HINT_OCCUPIED = "{7641C17C21D1296B}Configs/REDEN_Hint_VehicleOccupied.conf";
	
	protected static const ResourceName HINT_CONTAINS_SUPPLIES = "{5CC7AEAC46633039}Configs/REDEN_Hint_VehicleContainsSupplies.conf";

	//------------------------------------------------------------------------------------------------
	void RequestVehicleSwap(RplId vehicleId, int variantIndex)
	{
		Rpc(RpcRequestVehicleSwap, vehicleId, variantIndex);
	}

	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RpcRequestVehicleSwap(RplId vehicleId, int variantIndex)
	{
		Managed obj = Replication.FindItem(vehicleId);
		IEntity vehicle = IEntity.Cast(obj);

		if (!vehicle)
		{
			Print("Vehicle not found on server", LogLevel.ERROR);
			return;
		}

		REDEN_VehicleVariantComponent comp =
			REDEN_VehicleVariantComponent.Cast(
				vehicle.FindComponent(REDEN_VehicleVariantComponent)
			);

		if (!comp)
		{
			Print("REDEN_VehicleVariantComponent does not exist on vehicle entity", LogLevel.ERROR);
			return;
		}

		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(vehicle))
		{
			Rpc(RpcSwapResult, REDEN_VehicleSwapResult.VEHICLE_OCCUPIED);
			return;
		}

		if (!REDEN_VehicleVariantUtils.IsValidInventoryState(vehicle))
		{
			Rpc(RpcSwapResult, REDEN_VehicleSwapResult.INVENTORY_NOT_EMPTY);
			return;
		}
		
		if (REDEN_VehicleVariantUtils.VehicleHasSupplies(vehicle))
		{
			Rpc(RpcSwapResult, REDEN_VehicleSwapResult.VEHICLE_HAS_SUPPLIES);
			return;
		}

		comp.DoSwap(variantIndex);

		Rpc(RpcSwapResult, REDEN_VehicleSwapResult.SUCCESS);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void RpcSwapResult(REDEN_VehicleSwapResult result)
	{
		switch (result)
		{
			case REDEN_VehicleSwapResult.SUCCESS:
				break;

			case REDEN_VehicleSwapResult.INVENTORY_NOT_EMPTY:
			{
				Print("SWAP FAILED: vehicle inventory not empty", LogLevel.WARNING);

				Resource res = Resource.Load(HINT_INV_NOT_EMPTY);
				if (!res || !res.IsValid())
				{
					Print("Failed to load hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintUIInfo hintInfo = SCR_HintUIInfo.Cast(BaseContainerTools.CreateInstanceFromContainer(res.GetResource().ToBaseContainer()));
				if (!hintInfo)
				{
					Print("Failed to cast hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintManagerComponent.GetInstance().ShowHint(hintInfo);
				break;
			}

			case REDEN_VehicleSwapResult.VEHICLE_OCCUPIED:
			{
				Print("SWAP FAILED: vehicle must not be occupied", LogLevel.WARNING);

				Resource res = Resource.Load(HINT_INV_NOT_EMPTY);
				if (!res || !res.IsValid())
				{
					Print("Failed to load hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintUIInfo hintInfo = SCR_HintUIInfo.Cast(BaseContainerTools.CreateInstanceFromContainer(res.GetResource().ToBaseContainer()));
				if (!hintInfo)
				{
					Print("Failed to cast hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintManagerComponent.GetInstance().ShowHint(hintInfo);
				break;
			}
			
			case REDEN_VehicleSwapResult.VEHICLE_HAS_SUPPLIES:
			{
				Print("SWAP FAILED: vehicle must not contain supplies", LogLevel.WARNING);

				Resource res = Resource.Load(HINT_CONTAINS_SUPPLIES);
				if (!res || !res.IsValid())
				{
					Print("Failed to load hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintUIInfo hintInfo = SCR_HintUIInfo.Cast(BaseContainerTools.CreateInstanceFromContainer(res.GetResource().ToBaseContainer()));
				if (!hintInfo)
				{
					Print("Failed to cast hint resource", LogLevel.ERROR);
					return;
				}

				SCR_HintManagerComponent.GetInstance().ShowHint(hintInfo);
				break;
			}
		}
	}
}
