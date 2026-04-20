#include <Outpost2DLL.h>
#include <HFL.h>
#include <EnumSoundID.h>

// This source file uses the old "Outpost2DLL" API for certain features of TethysAPI that are broken,
// as well as an explanation for what's broken.
// Triggers: using any value for player other than -1 causes issues with mission objectives.
// Unit commands: seem to try to pass orders to the wrong unit?
// Ore hauling: Not implemented in TethysAPI (custom HFL branch required)
// SetSatelliteCount/GetSatelliteCount: Not implemented in TethysAPI

int CreateStarshipPartTrigger(int _part, const char* _callback)
{
	Trigger t = CreateCountTrigger(1, 1, -1, (map_id)_part, mapAny, 1, cmpGreaterEqual, _callback);	// Trigger doesn't fire if player != -1 (which is less broken than TethysAPI's weird victory condition bug)
	return t.Id();
}

// HFL stuff below
bool ToggleHFL(bool _init)
{
	if (_init)
	{
		return HFLInit();
	}
	else
	{
		return HFLCleanup();
	}
}

void Repair(int _repairingUnitId, int _unitToRepairId)
{
	UnitEx repairingUnit, unitToRepair;
	repairingUnit.SetId(_repairingUnitId);
	unitToRepair.SetId(_unitToRepairId);
	repairingUnit.DoRepair(unitToRepair);
}

void DoOreHauling(int _mineId, int _smelterId, int _truckId)
{
	UnitEx m, s, t;
	m.SetId(_mineId);
	s.SetId(_smelterId);
	t.SetId(_truckId);
	t.DoCargoRoute(m, s);
}

void TransferStructureKit(int _sfId, int _bay)
{
	UnitEx sf;
	sf.SetId(_sfId);
	sf.DoTransferCargo(_bay);
}

void MoveUnit(int _uId, int _x, int _y)
{
	Unit u;
	u.SetId(_uId);
	u.DoMove(LOCATION(_x, _y));
}

void DoBuildStructure(int _cvId, int _atX, int _atY)
{
	Unit u;
	u.SetId(_cvId);
	u.DoBuild(u.GetCargo(), LOCATION(_atX, _atY));
}

void DumpTruckCargo(int _uId)
{
	UnitEx u;
	u.SetId(_uId);
	u.DoDumpCargo();
}

void LoadOrUnloadCargo(int _uId, bool _load)
{
	UnitEx u;
	u.SetId(_uId);
	if (_load)
	{
		u.DoLoadCargo();
	}
	else
	{
		u.DoUnloadCargo();
	}
}

void GiveStarshipPart(int _pId, int _part)
{
	ExtPlayer[_pId].SetSatelliteCount((map_id)_part, 1);
}

int PlayerHasStarshipPart(int _pId, int _part)
{
	return ExtPlayer[_pId].GetSatelliteCount((map_id)_part);
}
