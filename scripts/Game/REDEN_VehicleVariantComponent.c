class REDEN_VehicleVariantComponentClass : ScriptComponentClass {}

class REDEN_VehicleVariantComponent : ScriptComponent
{
	[Attribute("", desc: "Vehicle Name")]
	string m_sVehicleName;

	[Attribute("", desc: "Vehicle Variants")]
	protected ref array<ref REDEN_VariantEntry> m_aVariants;

	//------------------------------------------------------------------------------------------------
	void DoSwap(int variantIndex)
	{
		if (!Replication.IsServer())
		{
			Print("DoSwap called on CLIENT - aborting", LogLevel.WARNING);
			return;
		}

		if (!m_aVariants || m_aVariants.Count() == 0)
		{
			Print("No variants specified for vehicle", LogLevel.ERROR);
			return;
		}

		if (variantIndex < 0 || variantIndex >= m_aVariants.Count())
		{
			Print("Invalid variant index provided", LogLevel.ERROR);
			return;
		}

		IEntity owner = GetOwner();
		if (!owner)
		{
			Print("Unable to get owning entity of component", LogLevel.ERROR);
			return;
		}

		// Validation
		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(owner))
			return;

		if (!REDEN_VehicleVariantUtils.IsValidInventoryState(owner))
			return;
		
		if (REDEN_VehicleVariantUtils.VehicleHasSupplies(owner))
			return;

		// Save transform
		vector pos = owner.GetOrigin();
		vector rot = owner.GetAngles();

		// Save fuel
		map<int, float> fuelTankMap = GetFuelSafe(owner);

		// Delete old vehicle (SERVER ONLY)
		SCR_EntityHelper.DeleteEntityAndChildren(owner);

		// Spawn new
		IEntity newVehicle = SpawnNewVariant(variantIndex, pos);
		if (!newVehicle)
		{
			Print("Unable to get new vehicle variant", LogLevel.ERROR);
			return;
		}

		newVehicle.SetAngles(rot);

		// Restore state
		SetFuelSafe(newVehicle, fuelTankMap);

		// Cleanup default inventory
		ClearVehicleInventory(newVehicle);
	}

	//------------------------------------------------------------------------------------------------
	void GetVariants(out array<ref REDEN_VariantEntry> variants)
	{
		variants = m_aVariants;
	}

	// =========================
	// Helpers
	// =========================

	protected IEntity SpawnNewVariant(int variantIndex, vector pos)
	{
		ResourceName prefab = m_aVariants[variantIndex].m_sResourceName;

		EntitySpawnParams params = new EntitySpawnParams();
		params.TransformMode = ETransformMode.WORLD;
		params.Transform[3] = pos;

		return GetGame().SpawnEntityPrefab(Resource.Load(prefab), GetGame().GetWorld(), params);
	}

	protected array<SCR_FuelNode> GetFuelNodes(IEntity vehicle)
	{
		SCR_FuelManagerComponent fuelComp = SCR_FuelManagerComponent.Cast(
			vehicle.FindComponent(SCR_FuelManagerComponent)
		);

		array<SCR_FuelNode> nodes = {};
		if (fuelComp)
			fuelComp.GetScriptedFuelNodesList(nodes);

		return nodes;
	}

	protected map<int, float> GetFuelSafe(IEntity vehicle)
	{
		map<int, float> result = new map<int, float>();

		foreach (SCR_FuelNode node : GetFuelNodes(vehicle))
		{
			result.Insert(node.GetFuelTankID(), node.GetFuel());
		}

		return result;
	}

	protected void SetFuelSafe(IEntity vehicle, map<int, float> data)
	{
		foreach (SCR_FuelNode node : GetFuelNodes(vehicle))
		{
			int id = node.GetFuelTankID();
			if (data.Contains(id))
				node.SetFuel(data[id]);
		}
	}

	protected void ClearVehicleInventory(IEntity vehicle)
	{
		SCR_VehicleInventoryStorageManagerComponent inv =
			SCR_VehicleInventoryStorageManagerComponent.Cast(
				vehicle.FindComponent(SCR_VehicleInventoryStorageManagerComponent)
			);

		if (!inv) {
			Print("Unable to get inventory of vehicle", LogLevel.WARNING);
			return;
		}

		array<IEntity> items = {};
		inv.GetItems(items);

		foreach (IEntity item : items)
		{
			if (item)
				SCR_EntityHelper.DeleteEntityAndChildren(item);
		}
	}
}
