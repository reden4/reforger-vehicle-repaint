class REDEN_VehicleVariantUtils
{
	//------------------------------------------------------------------------------------------------
	//! Occupant state is considered valid if vehicle has no occupants
	static bool IsValidOccupantState(IEntity vehicle)
	{
		SCR_BaseCompartmentManagerComponent compartmentComp = SCR_BaseCompartmentManagerComponent.Cast(vehicle.FindComponent(SCR_BaseCompartmentManagerComponent));
		if (!compartmentComp)
			return false;

		if (compartmentComp.GetOccupantCount() > 0)
			return false;

		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Inventory state is considered valid if vehicle has no items in the inventory
	static bool IsValidInventoryState(IEntity vehicle)
	{
		SCR_UniversalInventoryStorageComponent storage =
			SCR_UniversalInventoryStorageComponent.Cast(
				vehicle.FindComponent(SCR_UniversalInventoryStorageComponent)
			);

		if (!storage)
		{
			return false;
		}

		array<InventoryItemComponent> ownedItems = {};

		storage.GetOwnedItems(ownedItems, true);

		foreach (InventoryItemComponent itemComp : ownedItems)
		{
			if (!itemComp)
				continue;
		}

		return ownedItems.Count() == 0;
	}

	//------------------------------------------------------------------------------------------------
	//! Checks if the vehicle is near a repaint station entity (an entity with REDEN_RepaintStationComponent)
	static bool IsNearRepaintStation(IEntity vehicle)
	{
		vector pos = vehicle.GetOrigin();

		// Query entities within 5 meters
		return !GetGame().GetWorld().QueryEntitiesBySphere(
			pos,
			5.0,
			QueryCallbackForFindingRepaintStation,
			null,
			EQueryEntitiesFlags.ALL
		);
	}

	//------------------------------------------------------------------------------------------------
	protected static bool QueryCallbackForFindingRepaintStation(IEntity entity)
	{
		if (entity.FindComponent(REDEN_RepaintStationComponent))
		{
			return false; // stop query early if we find the a repaint station
		}

		return true; // continue searching
	}
	
	//------------------------------------------------------------------------------------------------
	static bool VehicleHasSupplies(IEntity vehicle)
	{
	    SCR_ResourceComponent resourceComponent =
	        SCR_ResourceComponent.FindResourceComponent(vehicle);
	
	    if (!resourceComponent)
	        return false;
	
	    float supplies;
	
	    if (!SCR_ResourceSystemHelper.GetStoredResources(
	        resourceComponent,
	        supplies,
	        EResourceType.SUPPLIES))
	        return false;
	
	    return supplies > 0;
	}
}
