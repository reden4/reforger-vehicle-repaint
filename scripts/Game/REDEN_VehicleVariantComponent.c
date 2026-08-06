class REDEN_VehicleVariantComponentClass : ScriptComponentClass {}

class REDEN_VehicleVariantComponent : ScriptComponent
{
	[Attribute("", desc: "Vehicle Name")]
	string m_sVehicleName;

	[Attribute("", desc: "Vehicle Variants")]
	protected ref array<ref REDEN_VariantEntry> m_aVariants;

	// === PUBLIC ENTRY POINT ===
	//------------------------------------------------------------------------------------------------
	void RequestVariantSwap(int variantIndex)
	{
		if (!Replication.IsServer())
		{
			// Send request to server
			Rpc(RpcDoSwap, variantIndex);
			return;
		}

		DoSwap(variantIndex);
	}

	// === RPC ===
	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RpcDoSwap(int variantIndex)
	{
		DoSwap(variantIndex);
	}

	// === CORE LOGIC ===
	//------------------------------------------------------------------------------------------------
	protected void DoSwap(int variantIndex)
	{
		if (!m_aVariants || variantIndex < 0 || variantIndex >= m_aVariants.Count())
			return;

		IEntity owner = GetOwner();
		if (!owner)
			return;

		//Need to ensure there are no occupants before doing the swap
		if (!REDEN_VehicleVariantUtils.IsValidOccupantState(owner))
			return;

		//Need to ensure the vehicle inventory is empty before doing the swap
		if (!REDEN_VehicleVariantUtils.IsValidInventoryState(owner)) {
			return;
		}

		// Save transform
		vector pos = owner.GetOrigin();
		vector rot = owner.GetAngles();

		// --- Save basic state ---
		map<int, float> fuelTankMap = GetFuelSafe(owner);

		// --- Delete old vehicle ---
		SCR_EntityHelper.DeleteEntityAndChildren(owner);

		// --- Spawn new variant ---
		IEntity newVehicle = SpawnNewVariant(variantIndex, pos);

		if (!newVehicle)
			return;

		newVehicle.SetAngles(rot);

		// --- Restore state ---
		SetFuelSafe(newVehicle, fuelTankMap);

		//Empty the new vehicle's inventory - may have spawned with default items e.g. bandages
		ClearVehicleInventory(newVehicle);
	}

	//------------------------------------------------------------------------------------------------
	void GetVariants(out array<ref REDEN_VariantEntry> variants)
	{
		variants = m_aVariants;
	}

	// =========================
	// === Helper functions ===
	// =========================
	//------------------------------------------------------------------------------------------------
	protected IEntity SpawnNewVariant(int variantIndex, vector pos)
	{
		ResourceName newPrefab = m_aVariants.Get(variantIndex).m_sResourceName;

		EntitySpawnParams params = new EntitySpawnParams();
		params.TransformMode = ETransformMode.WORLD;
		params.Transform[3] = pos;

		return GetGame().SpawnEntityPrefab(Resource.Load(newPrefab), GetGame().GetWorld(), params);
	}

	//------------------------------------------------------------------------------------------------
	protected array<SCR_FuelNode> GetFuelNodes(IEntity vehicle)
	{
		SCR_FuelManagerComponent fuelComp = SCR_FuelManagerComponent.Cast(vehicle.FindComponent(SCR_FuelManagerComponent));
		array<SCR_FuelNode> fuelNodes = {};
		if (fuelComp)
		{
			fuelComp.GetScriptedFuelNodesList(fuelNodes);
			return fuelNodes;
		}

		return fuelNodes;
	}

	//------------------------------------------------------------------------------------------------
	//! Get the fuel tank IDs and fuel amounts of a given vehicle
	//! \param[in] vehicle to get fuel tank info from
	//! \return map of fuel tank IDs and fuel amount
	protected map<int, float> GetFuelSafe(IEntity vehicle)
	{
		array<SCR_FuelNode> fuelNodes = GetFuelNodes(vehicle);
		map<int, float> fuelTankMap = new map<int, float>();
		foreach (SCR_FuelNode fuelNode : fuelNodes)
		{
			fuelTankMap.Insert(fuelNode.GetFuelTankID(), fuelNode.GetFuel())
		}

		return fuelTankMap;
	}

	//------------------------------------------------------------------------------------------------
	//! Set amount of fuel for each fuel tank on a given vehicle
	//! \param[in] map of fuel tank IDs and fuel amounts
	protected void SetFuelSafe(IEntity vehicle, map<int, float> fuelTankMap)
	{
		array<SCR_FuelNode> fuelNodes = GetFuelNodes(vehicle);
		foreach (SCR_FuelNode fuelNode : fuelNodes)
		{
			int fuelTankID = fuelNode.GetFuelTankID();
			float fuelAmount = fuelTankMap.Get(fuelTankID);
			fuelNode.SetFuel(fuelAmount);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void ClearVehicleInventory(IEntity vehicle)
	{
		SCR_VehicleInventoryStorageManagerComponent inventoryComp = SCR_VehicleInventoryStorageManagerComponent.Cast(vehicle.FindComponent(SCR_VehicleInventoryStorageManagerComponent));

		if (!inventoryComp)
			return;

		array<IEntity> inventoryItems = {};
		inventoryComp.GetItems(inventoryItems);

		foreach (IEntity item : inventoryItems)
		{
			if (item)
			{
				SCR_EntityHelper.DeleteEntityAndChildren(item);
			}
		}
	}
}
