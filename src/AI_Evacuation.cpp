#include <Tethys\API\API.h>
#include "MissionSetup.h"
#include "AI.h"
#include "OP2DLL.h"

using namespace Tethys;
using namespace Tethys::TethysAPI;

extern SaveData SD;

// This is some of the messiest code I've ever written.
// It (mostly) gets the job done, and it shouldn't be *that* hard to follow, but it's not pretty.

// --------------------------------------------------------------------------------------
// Prepare the evacuation units and start cleaning up the old base groups

MISSION_API void SetupEvac()
{
	// Spawn Blight
	int blightSpeed = 18;
	Game::CreateBlight(GameMap::At(253, 118), blightSpeed);
	Game::CreateBlight(GameMap::At(252, 118), blightSpeed);
	Game::CreateBlight(GameMap::At(251, 118), blightSpeed);
	Game::CreateBlight(GameMap::At(250, 118), blightSpeed);
	Game::CreateBlight(GameMap::At(254, 118), blightSpeed);
	Game::CreateBlight(GameMap::At(253, 117), blightSpeed);
	Game::CreateBlight(GameMap::At(252, 117), blightSpeed);
	Game::CreateBlight(GameMap::At(253, 116), blightSpeed);
	Game::CreateBlight(GameMap::At(252, 116), blightSpeed);
	Game::CreateBlight(GameMap::At(251, 116), blightSpeed);
	Game::CreateBlight(GameMap::At(253, 119), blightSpeed);
	Game::CreateBlight(GameMap::At(254, 119), blightSpeed);
	Game::CreateBlight(GameMap::At(253, 120), blightSpeed);
	Game::AddMessage("Microbe growth detected!", SoundID::Savnt278, -1, GameMap::At(253, 118));

	// Prepare ConVecs
	int numConVecsSoFar = 0;
	for (Unit u : SD.AiBase.SF)
	{
		if (u.GetType() == MapID::ConVec)
		{
			SD.AiBase.evac[SD.numEvacUnits].u = u;
			switch (numConVecsSoFar)
			{
			case 0:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(226+2, 10+1);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::CommandCenter;
				break;
			case 1:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(226+2, 16+2);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::StructureFactory;
				break;
			case 2:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(235+2, 5+2);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::CommonOreSmelter;
				break;
			case 3:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(226+2, 4+2);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::VehicleFactory;
				break;
			case 4:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(211+2, 5+2);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::RareOreSmelter;
				break;
			case 5:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(221+1, 5+1);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::Nursery;
				break;
			case 6:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(217+1, 10+1);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::University;
				break;
			case 7:
				SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(221+2, 10+1);
				SD.AiBase.evac[SD.numEvacUnits].cargo.convec = MapID::Agridome;
				break;
			}
			SD.numEvacUnits++;
			numConVecsSoFar++;
		}
	}

	// Prepare common ore trucks
	for (Unit u : SD.AiBase.Common[0])
	{
		if (u.GetType() == MapID::CargoTruck)
		{
			SD.AiBase.evac[SD.numEvacUnits].u = u;
			SD.AiBase.evac[SD.numEvacUnits].cargo.truck = CargoType::CommonMetal;
			SD.AiBase.evac[SD.numEvacUnits].destination = SD.AiBase.special[1].GetDockLocation();
			SD.numEvacUnits++;
		}
	}

	// Prepare rare ore trucks
	for (Unit u : SD.AiBase.Rare[0])
	{
		if (u.GetType() == MapID::CargoTruck)
		{
			SD.AiBase.evac[SD.numEvacUnits].u = u;
			SD.AiBase.evac[SD.numEvacUnits].cargo.truck = CargoType::RareMetal;
			SD.AiBase.evac[SD.numEvacUnits].destination = SD.AiBase.special[2].GetDockLocation();
			SD.numEvacUnits++;
		}
	}

	// Cleanup triggers and unit groups
	for (Unit u : SD.AiBase.SF)
	{
		SD.AiBase.SF.RemoveUnit(u);
	}
	SD.AiBase.SF.Destroy();

	for (Unit u : SD.AiBase.Common[0])
	{
		SD.AiBase.Common[0].RemoveUnit(u);
	}
	SD.AiBase.Common[0].Destroy();

	for (Unit u : SD.AiBase.Rare[0])
	{
		SD.AiBase.Rare[0].RemoveUnit(u);
	}
	SD.AiBase.Rare[0].Destroy();

	SD.CheckLab.Destroy();
	SD.CheckLab = CreateTimeTrigger(4, "ProcessEvac", false);

	// Update earthworker
	SD.AiBase.EW.SetRect(MapRect(GameMap::At(193, 1), GameMap::At(238, 24)));

	// CC to SF
	SD.AiBase.EW.RecordTube(GameMap::At(226, 12));
	SD.AiBase.EW.RecordTube(GameMap::At(226, 13));
	SD.AiBase.EW.RecordTube(GameMap::At(226, 14));

	// CC to Common Ore Smelter
	for (int x = 229; x < 236; x++)
	{
		SD.AiBase.EW.RecordTube(GameMap::At(x, 10));
	}
	SD.AiBase.EW.RecordTube(GameMap::At(235, 8));
	SD.AiBase.EW.RecordTube(GameMap::At(235, 9));

	// CC to VF
	SD.AiBase.EW.RecordTube(GameMap::At(226, 8));
	SD.AiBase.EW.RecordTube(GameMap::At(226, 7));

	// CC to Agridome
	SD.AiBase.EW.RecordTube(GameMap::At(224, 10));

	// Agridome to University
	SD.AiBase.EW.RecordTube(GameMap::At(219, 10));

	// VF to Nursery
	SD.AiBase.EW.RecordTube(GameMap::At(223, 5));

	// Nursery to Rare Ore Smelter
	for (int x = 214; x < 220; x++)
	{
		SD.AiBase.EW.RecordTube(GameMap::At(x, 5));
	}

	// Build new miners for new base
	SD.AiBase.VF[0].SetTargCount(MapID::RoboMiner, MapID::None, 2);
	SD.AiBase.VF[0].SetTargCount(MapID::GeoCon, MapID::None, 2);
	SD.AiBase.VF[1].SetTargCount(MapID::EvacuationTransport, MapID::None, 4);
	SD.AiBase.VF[0].SetRect(MapRect(GameMap::At(237, 30), GameMap::At(248, 34)));
	SD.AiBase.VF[1].SetRect(MapRect(GameMap::At(237, 30), GameMap::At(248, 34)));
	SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.VF[0], 10);
	SD.AiBase.VF[1].RecordVehReinforceGroup(SD.AiBase.VF[1], 10);

	// Create triggers to check for finished buildings
	SD.AiBase.Expand[0] = CreateTimeTrigger(8, "CheckSF", false);
	SD.AiBase.Expand[1] = CreateTimeTrigger(8, "CheckCommonSmelter1", false);
	SD.AiBase.Expand[2] = CreateTimeTrigger(8, "CheckVF1", false);
	SD.AiBase.Expand[3] = CreateTimeTrigger(8, "CheckRareSmelter1", false);

	// Move defenders up to cover new base, have staging group start patroling to defend units as they evacuate
	SD.AiBase.Defense.ClearGuardedRects();
	SD.AiBase.Defense.SetRect(MapRect(GameMap::At(200, 18), GameMap::At(209, 25)));
	SD.AiBase.Defense.AddGuardedRect(MapRect(GameMap::At(182, 1), GameMap::At(202, 33)));
	SD.AiBase.Defense.AddGuardedRect(MapRect(GameMap::At(206, 1), GameMap::At(256, 28)));
	SD.AiBase.Defense.AddGuardedRect(MapRect(GameMap::At(232, 29), GameMap::At(256, 33)));
	SD.AiBase.Defense.AddGuardedRect(MapRect(GameMap::At(212, 29), GameMap::At(219, 33)));
	SD.AiBase.Defense.AddGuardedRect(MapRect(GameMap::At(220, 29), GameMap::At(224, 30)));

	SD.AiBase.Staging.ClearGuardedRects();
	PatrolRoute Route1;
	Location Points1[] =
	{
		GameMap::At(231, 53),
		GameMap::At(231, 81),
		Location(-1,-1)
	};
	Route1.pWaypoints = Points1;
	SD.AiBase.Staging.SetPatrolMode(Route1);
	
}

// --------------------------------------------------------------------------------------
// ConVec stuff

int CheckBay(Unit sf, MapID toCheck)
{
	int bay = -1;
	bool emptyBay = false;
	int i;
	for (i = 0; i < 6; i++)
	{
		if (SD.AiBase.special[0].GetFactoryCargo(i).unitType == toCheck)
		{
			bay = i;
			break;
		}
		else if (SD.AiBase.special[0].GetFactoryCargo(i).unitType == MapID::None)
		{
			emptyBay = true;
		}
	}
	if (i == 6 && !emptyBay)
	{
		bay = -2;
	}

	// Returns bay # or -1 (not found) or -2 (all bays full)
	return bay;
}

Location GetConVecWaitLoc(int i)
{
	return GameMap::At(220 + i, 108);
}

bool ProcessConVecs(EvacUnit* eu, int i)
{
	uint8 building = FactoryBuilding::GetInstance(SD.AiBase.special[0].id_)->itemToProduce_;
	int bay = -1;
	switch (eu->state)
	{
	case EvacState::Wait:
		bay = CheckBay(SD.AiBase.special[0], eu->cargo.convec);
		if (bay >= 0)
		{
			eu->state = EvacState::WaitToLoad;
		}
		else if (building == 0 && bay == -1)
		{
			SD.AiBase.special[0].DoProduce(eu->cargo.convec);
			//eu->state = EvacState::LoadCargo;
		}
		break;
	case EvacState::WaitToLoad:
		if (eu->u.IsBusy())
		{
			return false;
		}
		/*
		else if (eu->u.GetLocation() == GetConVecWaitLoc(i) &&
			GameMap::GetUnitOnTile(SD.AiBase.special[0].GetDockLocation()).id_ == 0)
		{
			eu->state = EvacState::LoadCargo;
		}*/
		else
		{
			bool sfBusy = false;
			for (int j = 0; j < SD.numEvacUnits; j++)
			{
				if (SD.AiBase.evac[j].u.GetType() == MapID::ConVec &&
					SD.AiBase.evac[j].state == EvacState::LoadCargo)
				{
					sfBusy = true;
					break;
				}
			}
			if (!sfBusy)
			{
				eu->state = EvacState::LoadCargo;
			}
			else if (eu->u.GetLocation() != GetConVecWaitLoc(i))
			{
				MoveUnit(eu->u.id_, GetConVecWaitLoc(i).x, GetConVecWaitLoc(i).y);
			}
		}
		break;
	case EvacState::LoadCargo:
		if (eu->u.IsBusy())
		{
			return false;
		}
		else if (eu->u.GetCargo() == MapID::None)
		{
			if (eu->u.GetLocation() != SD.AiBase.special[0].GetDockLocation())
			{
				MoveUnit(eu->u.id_, SD.AiBase.special[0].GetDockLocation().x, SD.AiBase.special[0].GetDockLocation().y);
				//eu->u.DoMove(SD.AiBase.special[0].GetDockLocation());
			}
			else
			{
				bay = CheckBay(SD.AiBase.special[0], eu->cargo.convec);
				if (bay >= 0)
				{
					TransferStructureKit(SD.AiBase.special[0].id_, bay);
					eu->state = EvacState::HeadToNewBase;
				}
				else
				{
					eu->state = EvacState::Wait;
				}
			}
		}
		break;
	case EvacState::HeadToNewBase:
		if (!eu->u.IsBusy() && eu->u.GetActionTimer() == 0)
		{
			if (eu->u.GetCargo() != MapID::None)
			{
				//eu->u.DoBuild(eu->destination);
				DoBuildStructure(eu->u.id_, eu->destination.x, eu->destination.y);
			}
			/*
			else if (eu->u.GetLocation() != eu->destination && eu->u.GetCargo() == MapID::None)
			{
				eu->state = EvacState::Wait;
			}
			*/
			else if (SD.AiBase.SF.IsValid() && eu->u.GetCargo() == MapID::None)
			{
				SD.AiBase.SF.TakeUnit(eu->u);
				return true;
			}
		}
		break;
	}
	return false;
}

// --------------------------------------------------------------------------------------
// Main evacuation script logic

MISSION_API void ProcessEvac()
{
	int numDeadOrDone = 0;
	int bay = -1;

	// Populate miners
	if (SD.AiBase.VF[0].IsValid())
	{
		int numAccountedFor = 0;
		bool firstMiner = true;
		bool firstGeoCon = true;
		for (Unit u : SD.AiBase.VF[0])
		{
			if (u.GetType() == MapID::RoboMiner || u.GetType() == MapID::GeoCon)
			{
				numAccountedFor++;
			}
		}

		if (numAccountedFor == 4)
		{
			for (Unit u : SD.AiBase.VF[0])
			{
				if (u.GetType() == MapID::RoboMiner)
				{
					numAccountedFor++;
					SD.AiBase.evac[SD.numEvacUnits].u = u;
					SD.AiBase.evac[SD.numEvacUnits].state = EvacState::HeadToNewBase;
					if (firstMiner)
					{
						SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(240, 8);
						firstMiner = false;
					}
					else
					{
						SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(210, 9);
					}
					SD.numEvacUnits++;
				}
				else if (u.GetType() == MapID::GeoCon)
				{
					numAccountedFor++;
					SD.AiBase.evac[SD.numEvacUnits].u = u;
					SD.AiBase.evac[SD.numEvacUnits].state = EvacState::HeadToNewBase;
					if (firstGeoCon)
					{
						SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(249, 6);
						firstGeoCon = false;
					}
					else
					{
						SD.AiBase.evac[SD.numEvacUnits].destination = GameMap::At(246, 17);
					}
					SD.numEvacUnits++;
				}
			}
			SD.AiBase.VF[0].UnRecordVehGroup(SD.AiBase.VF[0]);
			SD.AiBase.VF[0].Destroy();
		}
	}

	// Populate transports
	if (SD.AiBase.VF[1].IsValid())
	{
		int numAccountedFor = 0;
		for (Unit u : SD.AiBase.VF[1])
		{
			if (u.GetType() == MapID::EvacuationTransport)
			{
				MoveUnit(u.id_, 230 + 31, 13 - 1);
				numAccountedFor++;
			}
		}
		if (numAccountedFor == 4)
		{
			SD.AiBase.VF[1].UnRecordVehGroup(SD.AiBase.VF[1]);
			SD.AiBase.VF[1].Destroy();
		}
	}

	// Idle old base
	Unit oldCc = GameMap::GetUnitOnTile(GameMap::At(223, 112));
	if (oldCc.id_ != 0 && !oldCc.IsIdled() && !oldCc.IsInfected())
	{
		// Check if every evac unit is at least out of waiting status
		bool okayToIdle = true;
		for (int i = 0; i < SD.numEvacUnits; i++)
		{
			if (SD.AiBase.evac[i].state == EvacState::Wait || SD.AiBase.evac[i].state == EvacState::WaitToLoad)
			{
				okayToIdle = false;
				break;
			}
		}
		if (SD.AiBase.VF[0].IsValid() || SD.AiBase.VF[1].IsValid())
		{
			okayToIdle = false;
		}
		if (okayToIdle)
		{
			for (Unit u : PlayerBuildingEnum(SD.AiBase.pId))
			{
				if (u.GetType() != MapID::GuardPost &&
					u.GetType() != MapID::CommonOreMine &&
					u.GetType() != MapID::RareOreMine &&
					u.GetType() != MapID::Tokamak &&
					u.GetType() != MapID::GeothermalPlant &&
					!u.IsInfected() &&
					u.GetLocation().y > 85)
				{
					u.DoIdle();
				}
			}
		}
	}

	// Process evacuation units list
	for (int i = 0; i < SD.numEvacUnits; i++)
	{
		EvacUnit *eu = &SD.AiBase.evac[i];

		if (eu->u.id_ == -1)
		{
			numDeadOrDone++;
			continue;
		}
		else if (!eu->u.IsLive())
		{
			numDeadOrDone++;
			eu->u.id_ = -1;
			continue;
		}
		else
		{
			// Cargo trucks
			if (eu->u.GetType() == MapID::CargoTruck)
			{
				switch (eu->state)
				{
				case EvacState::Wait:
					if (eu->u.GetTruckCargo().cargoType == CargoType::Empty)
					{
						eu->state = EvacState::WaitToLoad;
					}
					else if (eu->u.GetAction() == ActionType::Move || eu->u.GetActionTimer() == 0)
					{
						//eu->u.DoDumpCargo();
						DumpTruckCargo(eu->u.id_);
					}
					break;
				case EvacState::WaitToLoad:
					if (eu->u.GetActionTimer() != 0)
					{
						continue;
					}
					if (eu->u.GetLocation() != eu->destination)
					{
						MoveUnit(eu->u.id_, eu->destination.x, eu->destination.y);
					}
					else
					{
						if (eu->u.GetTruckCargo().cargoType == CargoType::Empty)
						{
							if (eu->cargo.truck == CargoType::CommonMetal)
							{
								// Cheat
								if (Player[SD.AiBase.pId].GetCommonOre() < 1000)
								{
									Player[SD.AiBase.pId].SetCommonOre(1100);
								}
								SD.AiBase.special[1].DoLoadCargo();
							}
							else
							{
								// Cheat
								if (Player[SD.AiBase.pId].GetRareOre() < 1000)
								{
									Player[SD.AiBase.pId].SetRareOre(1100);
								}
								SD.AiBase.special[2].DoLoadCargo();
							}
						}
						else
						{
							if (eu->cargo.truck == CargoType::CommonMetal)
							{
								eu->destination = GameMap::At(236, 5);
							}
							else if (eu->cargo.truck == CargoType::RareMetal)
							{
								eu->destination = GameMap::At(211, 5);
							}
							eu->state = EvacState::HeadToNewBase;
						}
					}
					break;
				case EvacState::HeadToNewBase:
					if (MapRect(GameMap::At(237, 20), GameMap::At(242, 25)).Contains(eu->u.GetLocation()))
					{
						eu->state = EvacState::AtNewBase;
					}
					else if (eu->u.GetAction() != ActionType::Move)
					{
						MoveUnit(eu->u.id_, 239 + 31, 22 - 1);
					}
					break;
				case EvacState::AtNewBase:
					if (eu->u.GetActionTimer() != 0)
					{
						continue;
					}
					if (eu->u.GetTruckCargo().cargoType == CargoType::Empty)
					{
						eu->u.id_ = -1;
						numDeadOrDone++;

						// Check if we can start hauling ore
						if (eu->cargo.truck == CargoType::CommonMetal && SD.AiBase.Common[0].IsValid())
						{
							int numTrucks = 0;
							for (int j = 0; j < SD.numEvacUnits; j++)
							{
								EvacUnit* toCheck = &SD.AiBase.evac[j];
								if (toCheck->cargo.truck == CargoType::CommonMetal && toCheck->u.id_ == -1)
								{
									numTrucks++;
								}
							}
							if (numTrucks == 5)
							{
								numTrucks = 0;
								for (ClosestEnumerator::Result r : ClosestEnumerator(SD.AiBase.special[0].GetLocation()))
								{
									Unit u = r.first;
									if (u.GetType() == MapID::CargoTruck && u.GetOwner() == SD.AiBase.pId)
									{
										SD.AiBase.Common[0].TakeUnit(u);
										numTrucks++;
										if (numTrucks >= 2)
										{
											break;
										}
									}
								}
							}
						}
						else if (eu->cargo.truck == CargoType::RareMetal)
						{
							int numTrucks = 0;
							for (int j = 0; j < SD.numEvacUnits; j++)
							{
								EvacUnit* toCheck = &SD.AiBase.evac[j];
								if (toCheck->cargo.truck == CargoType::RareMetal && toCheck->u.id_ == -1)
								{
									numTrucks++;
								}
							}
							if (numTrucks == 3)
							{
								numTrucks = 0;
								for (ClosestEnumerator::Result r : ClosestEnumerator(SD.AiBase.special[1].GetLocation()))
								{
									Unit u = r.first;
									if (u.GetType() == MapID::CargoTruck && u.GetOwner() == SD.AiBase.pId)
									{
										SD.AiBase.Rare[0].TakeUnit(u);
										numTrucks++;
										if (numTrucks >= 2)
										{
											break;
										}
									}
								}
							}
						}
					}
					else if (eu->cargo.truck == CargoType::CommonMetal)
					{
						if (SD.AiBase.Common[0].IsValid())
						{
							if (eu->u.GetLocation() == SD.AiBase.special[0].GetDockLocation() && eu->u.GetActionTimer() == 0)
							{
								SD.AiBase.special[0].DoUnloadCargo();
								//LoadOrUnloadCargo(eu->u.id_, false);
							}
							else
							{
								MoveUnit(eu->u.id_, SD.AiBase.special[0].GetDockLocation().x, SD.AiBase.special[0].GetDockLocation().y);
							}
						}
					}
					else if (eu->cargo.truck == CargoType::RareMetal)
					{
						if (SD.AiBase.Rare[0].IsValid())
						{
							if (eu->u.GetLocation() == SD.AiBase.special[1].GetDockLocation() && eu->u.GetActionTimer() == 0)
							{
								SD.AiBase.special[1].DoUnloadCargo();
							}
							else
							{
								MoveUnit(eu->u.id_, SD.AiBase.special[1].GetDockLocation().x, SD.AiBase.special[1].GetDockLocation().y);
							}
						}
					}
				}
			}

			// ConVecs
			else if (eu->u.GetType() == MapID::ConVec)
			{
				if (ProcessConVecs(eu, i))
				{
					numDeadOrDone++;
					eu->u.id_ = -1;
				}
			}

			// Miners
			else if (eu->u.GetType() == MapID::RoboMiner || eu->u.GetType() == MapID::GeoCon)
			{
				if (eu->u.GetAction() != ActionType::Move)
				{
					eu->u.DoDeploy(eu->destination);
				}
				else if (eu->u.GetLocation() == eu->destination)
				{
					numDeadOrDone++;
					//eu->u.id_ = -1;
				}
			}
		}
	}

	if (numDeadOrDone == SD.numEvacUnits)
	{
		// Check if we still somehow haven't started hauling ore
		if (SD.AiBase.Common[0].GetFirstOfType(MapID::CargoTruck, MapID::None).id_ == 0)
		{
			int numTrucks = 0;
			for (ClosestEnumerator::Result r : ClosestEnumerator(SD.AiBase.special[0].GetLocation()))
			{
				Unit u = r.first;
				if (u.GetType() == MapID::CargoTruck && u.GetOwner() == SD.AiBase.pId)
				{
					SD.AiBase.Common[0].TakeUnit(u);
					numTrucks++;
					if (numTrucks >= 2)
					{
						break;
					}
				}
			}
		}
		if (SD.AiBase.Rare[0].GetFirstOfType(MapID::CargoTruck, MapID::None).id_ == 0)
		{
			int numTrucks = 0;
			for (ClosestEnumerator::Result r : ClosestEnumerator(SD.AiBase.special[1].GetLocation()))
			{
				Unit u = r.first;
				if (u.GetType() == MapID::CargoTruck && u.GetOwner() == SD.AiBase.pId)
				{
					SD.AiBase.Rare[0].TakeUnit(u);
					numTrucks++;
					if (numTrucks >= 2)
					{
						break;
					}
				}
			}
		}

		// Record build orders
		SD.AiBase.SF.RecordBuilding(GameMap::At(235, 5), MapID::CommonOreSmelter);
		SD.AiBase.SF.RecordBuilding(GameMap::At(226, 4), MapID::VehicleFactory);
		SD.AiBase.SF.RecordBuilding(GameMap::At(211, 5), MapID::RareOreSmelter);
		SD.AiBase.SF.RecordBuilding(GameMap::At(221, 10), MapID::Agridome);
		SD.AiBase.SF.RecordBuilding(GameMap::At(221, 5), MapID::Nursery);
		SD.AiBase.SF.RecordBuilding(GameMap::At(217, 10), MapID::University);

		SD.AiBase.SF.RecordBuilding(GameMap::At(217, 5), MapID::RobotCommand);
		SD.AiBase.Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(216, 4), GameMap::At(218, 6)), MapID::RobotCommand, 1, MapID::Any, 0, "AiBase_BuiltRCC", SD.AiBase.pId, true);

		// Setup repair group
		SD.AiBase.Repair.SetRect(MapRect(GameMap::At(229, 9), GameMap::At(233, 16)));
		SD.AiBase.Repair.SetTargCount(MapID::RepairVehicle, MapID::None, 1);
		SD.AiBase.RepairCheck = CreateTimeTrigger(24, "AiRepairCheck", false);

		// Set up VF reinforcement
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.Common[0], 5);
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.Rare[0], 5);
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.SF, 7);
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.Defense, 12);
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.Repair, 10);
		SD.AiBase.VF[0].RecordVehReinforceGroup(SD.AiBase.EW, 10);
		SD.AiBase.VF[0].RecordBuilding(GameMap::At(240, 8), MapID::CommonOreMine);
		SD.AiBase.VF[0].RecordBuilding(GameMap::At(210, 9), MapID::CommonOreMine);
		SD.AiBase.VF[0].RecordBuilding(GameMap::At(249, 6), MapID::GeothermalPlant);
		SD.AiBase.VF[0].RecordBuilding(GameMap::At(246, 17), MapID::GeothermalPlant);

		// Redeploy patrol group
		SD.AiBase.Staging.ClearPatrolMode();
		SD.AiBase.Staging.SetRect(MapRect(GameMap::At(237, 23), GameMap::At(246, 29)));
		SD.AiBase.Staging.AddGuardedRect(MapRect(GameMap::At(182, 1), GameMap::At(202, 33)));
		SD.AiBase.Staging.AddGuardedRect(MapRect(GameMap::At(206, 1), GameMap::At(256, 28)));
		SD.AiBase.Staging.AddGuardedRect(MapRect(GameMap::At(232, 29), GameMap::At(256, 33)));
		SD.AiBase.Staging.AddGuardedRect(MapRect(GameMap::At(212, 29), GameMap::At(219, 33)));
		SD.AiBase.Staging.AddGuardedRect(MapRect(GameMap::At(220, 29), GameMap::At(224, 30)));

		// Setup AI base status check
		SD.AiBase.StatusCheck = CreateTimeTrigger(4, "AiStatusCheck", false);
		if (SD.difficultyLevel < 3)
		{
			SD.AiBase.nextAttackTick = 35030;
		}
		else if (SD.difficultyLevel < 5)
		{
			SD.AiBase.nextAttackTick = 32730;
		}
		else if (SD.difficultyLevel < 9)
		{
			SD.AiBase.nextAttackTick = 27030;
		}
		else
		{
			SD.AiBase.nextAttackTick = 23811;
		}
		SD.AiBase.attackNum = 1;

		// Finally, clean up this mess of a trigger before it has a chance to break something.
		SD.CheckLab.Destroy();
	}
}

MISSION_API void CheckSF()
{
	Unit u;
	u = GameMap::GetUnitOnTile(GameMap::At(226, 16));
	if (u.id_ != 0 && u.GetType() == MapID::StructureFactory && !u.IsUnderConstruction())
	{
		SD.AiBase.SF = CreateBuildingGroup(SD.AiBase.pId);
		SD.AiBase.SF.SetRect(MapRect(GameMap::At(224, 17), GameMap::At(229, 22)));
		SD.AiBase.SF.TakeUnit(u);
		SD.AiBase.Expand[0].Destroy();
	}
}

MISSION_API void CheckCommonSmelter1()
{
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(235, 5));
	m = GameMap::GetUnitOnTile(GameMap::At(240, 8));
	if (s.id_ != 0 && s.GetType() == MapID::CommonOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::CommonOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.special[0] = s;
		SD.AiBase.Common[0] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Common[0].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Common[0].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		SD.AiBase.Expand[1].Destroy();
	}
}

MISSION_API void CheckVF1()
{
	Unit u;
	u = GameMap::GetUnitOnTile(GameMap::At(226, 4));
	if (u.id_ != 0 && u.GetType() == MapID::VehicleFactory && !u.IsUnderConstruction())
	{
		SD.AiBase.VF[0] = CreateBuildingGroup(SD.AiBase.pId);
		SD.AiBase.VF[0].TakeUnit(u);
		SD.AiBase.Expand[2].Destroy();
	}
}

MISSION_API void CheckRareSmelter1()
{
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(211, 5));
	m = GameMap::GetUnitOnTile(GameMap::At(210, 9));
	if (s.id_ != 0 && s.GetType() == MapID::RareOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::RareOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.special[1] = s;
		SD.AiBase.Rare[0] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Rare[0].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Rare[0].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		SD.AiBase.Expand[3].Destroy();
	}
}
