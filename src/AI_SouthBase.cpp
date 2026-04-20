#include "AI.h"
#include "OP2DLL.h"

extern SaveData SD;
AiData* base = &SD.AiBase;

MapRect GetMiningGroupRect(Location a, Location b)
{
	return MapRect(a.x < b.x ? a.x - 1 : b.x - 1, a.y < b.y ? a.y - 1 : b.y - 1, a.x > b.x ? a.x + 1 : b.x + 1, a.y > b.y ? a.y + 1 : b.y + 1);
}	

void SetupAi(int pId)
{
	Unit u, Mine;

	Player[pId].GoEden();
	Player[pId].SetTechLevel(4);
	Player[pId].MarkResearchComplete(5051);	// Robot Assist Mechanic (E)
	Player[pId].MarkResearchComplete(7213);	// Advanced Robotic Manipulator Arm (E)
	Player[pId].MarkResearchComplete(5071);	// Hazardous Research Facility
	Player[pId].MarkResearchComplete(5110);	// Rare Ore Processing
	Player[pId].MarkResearchComplete(5115);	// Geothermal Power
	Player[pId].MarkResearchComplete(8301);	// Efficiency Engineering (E)
	Player[pId].MarkResearchComplete(8104); // Expanded Housing
	Player[pId].MarkResearchComplete(5101);	// Consumerism
	MapObjectType::GetInstance(MapID::Tube)->playerStats_[pId].commonCost = 0;	// cheat
	Player[pId].CenterViewOn(GameMap::At(223, 112));
	SD.AiBase.pId = pId;

	Player[pId].SetCommonOre(12800);
	Player[pId].SetRareOre(7400);
	Player[pId].SetWorkers(45);
	Player[pId].SetScientists(35);
	Player[pId].SetKids(30);
	Player[pId].SetFoodStored(12000);

	base->SF = CreateBuildingGroup(pId);
	base->SF.SetRect(MapRect(GameMap::At(207, 98), GameMap::At(243, 120)));
	base->SF.SetRect(MapRect(GameMap::At(207, 98), GameMap::At(243, 120)));
	base->EW = CreateBuildingGroup(pId);
	base->EW.SetRect(MapRect(GameMap::At(207, 100), GameMap::At(246, 116)));
	base->VF[0] = CreateBuildingGroup(pId);
	base->VF[1] = CreateBuildingGroup(pId);
	base->Common[0] = CreateMiningGroup(pId);
	base->Rare[0] = CreateMiningGroup(pId);
	base->Repair = CreateBuildingGroup(pId);
	base->Defense = CreateFightGroup(pId);
	base->Staging = CreateFightGroup(pId);
	base->Attacking = CreateFightGroup(pId);
	base->Staging.SetRect(MapRect(GameMap::At(231, 87), GameMap::At(256, 96)));
	base->Defense.SetRect(MapRect(GameMap::At(203, 102), GameMap::At(209, 126)));
	base->Defense.AddGuardedRect(MapRect(GameMap::At(189, 94), GameMap::At(256, 127)));
	base->Staging.AddGuardedRect(MapRect(GameMap::At(189, 94), GameMap::At(256, 127)));
	base->Attacking.SetAttackType(MapID::CommandCenter);
	base->Attacking.DoAttackEnemy();
	base->attackNum = -1;

	// AI main base structures
	Game::CreateMine(GameMap::At(244, 98), MineType::CommonOre, OreYield::Bar3, OreVariant::High);
	Game::CreateMine(GameMap::At(212, 125), MineType::RareOre, OreYield::Bar3, OreVariant::High);
	Game::CreateMine(GameMap::At(249, 110), MineType::Fumarole, OreYield::Random, OreVariant::Random);

	Game::CreateUnit(MapID::CommandCenter, GameMap::At(223, 112), pId, MapID::None, UnitDirection::East, 0);
	base->special[0] = Game::CreateUnit(MapID::StructureFactory, GameMap::At(223, 104), pId);
	base->SF.TakeUnit(base->special[0]);
	base->special[0].SetFactoryCargo(0, MapID::CommandCenter);
	base->special[0].SetFactoryCargo(1, MapID::StructureFactory);
	base->special[0].SetFactoryCargo(2, MapID::CommonOreSmelter);
	base->special[0].SetFactoryCargo(3, MapID::VehicleFactory);
	base->special[0].SetFactoryCargo(4, MapID::RareOreSmelter);
	base->special[1] = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(235, 97), pId);
	Mine = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(244, 98), pId, MapID::None);
	base->Common[0].Setup(Mine, base->special[1], GetMiningGroupRect(base->special[1].GetLocation(), Mine.GetLocation()));
	Game::CreateUnit(MapID::Tokamak, GameMap::At(205, 97), pId, MapID::None);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(239, 124), pId, MapID::None);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(227, 125), pId, MapID::None);
	base->special[2] = Game::CreateUnit(MapID::RareOreSmelter, GameMap::At(208, 118), pId);
	Mine = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(212, 125), pId, MapID::None);
	base->Rare[0].Setup(Mine, base->special[2], GetMiningGroupRect(base->special[2].GetLocation(), Mine.GetLocation()));
	SD.Lab = Game::CreateUnit(MapID::AdvancedLab, GameMap::At(253, 118), pId);
	SD.Lab.SetFlag(MoFlagBldNoExplosionOnDeath, true);
	Game::CreateUnit(MapID::StandardLab, GameMap::At(223, 118), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(217, 118), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(231, 118), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(203, 105), pId);
	u = Game::CreateUnit(MapID::VehicleFactory, GameMap::At(232, 104), pId);
	base->VF[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::VehicleFactory, GameMap::At(209, 112), pId);
	base->VF[1].TakeUnit(u);
	Game::CreateUnit(MapID::RobotCommand, GameMap::At(217, 112), pId);
	Game::CreateUnit(MapID::University, GameMap::At(210, 105), pId);
	Game::CreateUnit(MapID::Nursery, GameMap::At(239, 105), pId);
	Game::CreateUnit(MapID::AdvancedResidence, GameMap::At(231, 112), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(217, 101), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(211, 101), pId);
	Game::CreateUnit(MapID::MedicalCenter, GameMap::At(236, 92), pId);
	Game::CreateUnit(MapID::MedicalCenter, GameMap::At(214, 101), pId);
	Game::CreateUnit(MapID::GORF, GameMap::At(238, 116), pId);
	Game::CreateUnit(MapID::DIRT, GameMap::At(202, 112), pId);
	Game::CreateUnit(MapID::DIRT, GameMap::At(238, 109), pId);
	Game::CreateUnit(MapID::Garage, GameMap::At(216, 105), pId);
	//Unit cs, rs, t1, t2;
	/*cs = */ Game::CreateUnit(MapID::CommonStorage, GameMap::At(199, 112), pId);
	/*rs = */ Game::CreateUnit(MapID::RareStorage, GameMap::At(234, 113), pId);
	//t1 = Game::CreateUnit(MapID::CargoTruck, GameMap::At(199, 112), pId);
	//t2 = Game::CreateUnit(MapID::CargoTruck, GameMap::At(234, 113), pId);
	//t1.DoLoadCargo();
	//rs.DoLoadCargo();
	Game::CreateUnit(MapID::GuardPost, GameMap::At(219, 103), pId, MapID::Laser);
	Game::CreateUnit(MapID::GuardPost, GameMap::At(220, 109), pId, MapID::Laser);
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(222, 109));
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(220, 111));
	Game::CreateUnit(MapID::GuardPost, GameMap::At(204, 119), pId, MapID::Laser);
	Game::CreateUnit(MapID::GuardPost, GameMap::At(222, 120), pId, MapID::Laser);
	Game::CreateUnit(MapID::GuardPost, GameMap::At(207, 103), pId, MapID::Laser);
	Game::CreateUnit(MapID::GuardPost, GameMap::At(231, 96), pId, MapID::Laser);
	Game::CreateUnit(MapID::GuardPost, GameMap::At(237, 101), pId, MapID::Laser);
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(236, 101));

	// ConVecs
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(221, 107), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(225, 107), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(223, 107), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(224, 108), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(226, 108), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(222, 108), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(225, 109), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);
	u = Game::CreateUnit(MapID::ConVec, GameMap::At(227, 109), pId, MapID::None, UnitDirection::West);
	base->SF.TakeUnit(u);

	// Common ore trucks
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(237, 99), pId);
	base->Common[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(241, 99), pId);
	base->Common[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(239, 99), pId);
	base->Common[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(238, 100), pId);
	base->Common[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(240, 100), pId);
	base->Common[0].TakeUnit(u);

	// Rare ore trucks
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(213, 122), pId, MapID::None, UnitDirection::West);
	base->Rare[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(211, 122), pId, MapID::None, UnitDirection::West);
	base->Rare[0].TakeUnit(u);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(209, 122), pId, MapID::None, UnitDirection::West);
	base->Rare[0].TakeUnit(u);

	// Misc Vehicles
	//Game::CreateUnit(MapID::RoboMiner, GameMap::At(225, 99), pId, MapID::None);
	u = Game::CreateUnit(MapID::Earthworker, GameMap::At(227, 100), pId, MapID::None);
	base->EW.TakeUnit(u);

	// Defenders (will become patrol group, then first attack group)
	MapID unitType = MapID::Lynx;
	if (SD.difficultyLevel > 10)
	{
		unitType = MapID::Panther;
	}

	//for (int x = 239; x < 243; x++)
	for (int x = 239; x < 242; ++x)
	{
		u = Game::CreateUnit(unitType, GameMap::At(x, 89), pId, MapID::Laser);
		base->Staging.TakeUnit(u);
		if (SD.difficultyLevel > 5 || Game::InitialUnits() > 4)
		{
			u = Game::CreateUnit(unitType, GameMap::At(x + 1, 91), pId, MapID::Laser);
			base->Staging.TakeUnit(u);
		}
	}
	//base->Staging.SetTargCount(MapID::Lynx, MapID::Laser, 12);
	base->Staging.SetTargCount(unitType, MapID::Laser, 3 * ((SD.difficultyLevel / 5) + 1));	// Min: 3; Max: 3 * ((15/5)+1) = 3 * (3+1) = 12
	base->VF[0].RecordVehReinforceGroup(base->Staging, 12);

	// Defenders (real defenders this time, will become second attack group eventually)
	int stopAt = 111;
	if ((SD.difficultyLevel > 7 && SD.difficultyLevel < 11) || SD.difficultyLevel > 13)
	{
		stopAt = 114;
	}
	
	for (int y = 107; y < stopAt; ++y)
	{
		u = Game::CreateUnit(unitType, GameMap::At(187, y), pId, MapID::Laser);
		base->Defense.TakeUnit(u);
		if ((SD.difficultyLevel > 8 && SD.difficultyLevel < 11) || SD.difficultyLevel > 13)
		{
			u = Game::CreateUnit(unitType, GameMap::At(191, y - 3), pId, MapID::Laser);
			base->Defense.TakeUnit(u);
		}
	}
	base->Defense.SetTargCount(unitType, MapID::Laser, 4 * ((SD.difficultyLevel / 3) + 1));		// Min: 5; Max: 24
	base->VF[1].RecordVehReinforceGroup(base->Defense, 20);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(223, 114), GameMap::At(223, 116)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(226, 118), GameMap::At(229, 118)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(231, 115), GameMap::At(231, 116)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(234, 118), GameMap::At(238, 118)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(238, 111), GameMap::At(238, 114)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(223, 114), GameMap::At(223, 116)));
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(239, 107));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(232, 107), GameMap::At(232, 110)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(235, 100), GameMap::At(235, 104)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(236, 104), GameMap::At(237, 104)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(226, 104), GameMap::At(229, 104)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(223, 107), GameMap::At(223, 110)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(219, 105), GameMap::At(220, 105)));
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(217, 103));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(210, 103), GameMap::At(211, 103)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(210, 107), GameMap::At(210, 110)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(209, 115), GameMap::At(209, 116)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(211, 118), GameMap::At(215, 118)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(220, 118), GameMap::At(221, 118)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(205, 112), GameMap::At(206, 112)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(203, 107), GameMap::At(203, 110)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(212, 112), GameMap::At(215, 112)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(219, 112), GameMap::At(221, 112)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(236, 94), GameMap::At(236, 95)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(206, 105), GameMap::At(208, 105)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(241, 116), GameMap::At(245, 116)));
	Game::CreateWallOrTube(MapID::Tube, GameMap::At(245, 117));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(245, 118), GameMap::At(251, 118)));

	// Window dressing
	base->SF.RecordBuilding(GameMap::At(184, 101), MapID::GuardPost, MapID::Laser);
	base->SF.RecordBuilding(GameMap::At(177, 102), MapID::GuardPost, MapID::Laser);
	base->SF.RecordBuilding(GameMap::At(166, 122), MapID::GuardPost, MapID::Laser);
	base->VF[1].RecordBuilding(GameMap::At(249, 110), MapID::GeothermalPlant);

	// Timer for Blight and evacuation
	SD.CheckLab = CreateTimeTrigger(8, "CheckLab", false);
}

MISSION_API void CheckLab()
{
	if (Game::Tick() >= 6901 || !SD.Lab.IsLive() || SD.Lab.GetDamage() >= 600)
	{
		// Manage triggers
		SD.CheckLab.Destroy();
		SD.CheckLab = CreateTimeTrigger(16, "SetupEvac");	// Slight delay, otherwise Blight will infect the lab as it's dying and respawn it
	}
}
