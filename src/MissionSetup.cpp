#include "MissionSetup.h"
#include "OP2DLL.h"
#include "PlayerEvents/PlayerEvents.h"

void SetupMission()
{
	Game::SetDaylightEverywhere(false);
	GameMap::SetInitialLightLevel(50);
	Game::SetDaylightMoves(true);

	// Even with morale unsteady, players get 100 marks of fair morale, otherwise it will crash and stay low for a long time.
	if (Game::InitialUnits() == 0xF)
	{
		Game::ForceMoraleLevel(MoraleLevel::Excellent);
	}
	else if (!Game::UsesMorale())
	{
		Game::ForceMoraleLevel(MoraleLevel::Fair);
	}
	else
	{
		Game::ForceMoraleLevel(MoraleLevel::Good);
	}
	SD.Setup = CreateTimeTrigger(10000, "DelayedSetup");

	DoRandomBases();

	// Disasters
	SD.DC.SetLavaTiles({ CellType::MediumPassible2, CellType::SlowPassible1, CellType::SlowPassible2 });
	/*
	GameMap::SetLavaPossible(GameMap::At(222, 85), true);
	for (int y = 49; y < 256; y++)
	{
		GameMap::SetLavaPossible(GameMap::At(256, y), true);
	}
	*/
	GameMap::SetInitialLightLevel(100);
	SD.DC.DefineVolcano(GameMap::At(214, 81), 21830, 23405, disVolcanoDir::volSouth, disSpeed::spdFast);
	SD.DC.SetCallbackTrigger("DisasterCreator_Callback", 200);
	SD.DC.SetMinimumWait(3105);

	SD.DC.EnableDisaster(disType::disQuake);
	SD.DC.EnableDisaster(disType::disStorm);
	SD.DC.EnableDisaster(disType::disNone);

	SD.DC.SetDisasterTypeWeight(disType::disNone, 100);

	SD.DC.SetDisasterPowerWeight(disPower::pwrLow, 100);
	SD.DC.SetDisasterTargetWeight(disTarget::trgZone, 100);

	SD.DC.AddDisasterZone(disType::disStorm, MapRect(GameMap::At(130, 4), GameMap::At(190, 120)));
	SD.DC.AddDisasterZone(disType::disStorm, MapRect(GameMap::At(5, 4), GameMap::At(12, 120)));
	SD.DC.AddDisasterZone(disType::disQuake, MapRect(GameMap::At(78, 9), GameMap::At(162, 78)));
	SD.DC.AddDisasterZone(disType::disQuake, MapRect(GameMap::At(92, 79), GameMap::At(162, 118)));
	SD.DC.AddDisasterZone(disType::disVortex, MapRect(GameMap::At(78, 24), GameMap::At(173, 50)));
	SD.DC.AddDisasterZone(disType::disVortex, MapRect(GameMap::At(101, 103), GameMap::At(200, 112)));
	SD.DC.AddDisasterZone(disType::disMeteor, MapRect(GameMap::At(3, 3), GameMap::At(92, 124)));

	SD.DisasterSettings = CreateTimeTrigger(36000, "UpgradeDisasters1");

	// I picked these songs mostly at random!
	SongID CZSurv[] = { SongID::Eden11, SongID::Eden21, SongID::EP51, SongID::Plymth11, SongID::Static05, SongID::EP41, SongID::Plymth21, SongID::Eden31 };
	Game::SetMusicPlayList(8, 0, CZSurv);

	// Prevent the Blight from spreading in the eastern buffer region
	for (int y = 1; y <= 128; ++y)
	{
		GameMap::SetCellType(GameMap::At(257, y), CellType::MicrobeWall);
	}

#ifndef _COLONY
	SD.Pe_ShareMicrobeWallUpgrade = CreateMicrobeWallUpgradeCheck();
	SD.Pe_ShareLavaWallUpgrade = CreateLavaWallUpgradeCheck();
#endif
}

#ifdef _COLONY
void SetupVictoryConditions()
{
	// Evacuation Module
	SD.EvacMod[0] = CreateCountTrigger(MapID::EvacuationModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.EvacMod[1] = CreateVictoryCondition(SD.EvacMod[0], "Evacuate 200 colonists to the starship.");

	// Food Cargo
	SD.FodCarg[0] = CreateCountTrigger(MapID::FoodCargo, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.FodCarg[1] = CreateVictoryCondition(SD.FodCarg[0], "Evacuate 10000 units of food to the starship.");

	// Rare Metals Cargo
	SD.RarCarg[0] = CreateCountTrigger(MapID::RareMetalsCargo, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.RarCarg[1] = CreateVictoryCondition(SD.RarCarg[0], "Evacuate 10000 units of Rare Metals to the starship.");

	// Common Metals Cargo
	SD.ComCarg[0] = CreateCountTrigger(MapID::CommonMetalsCargo, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.ComCarg[1] = CreateVictoryCondition(SD.ComCarg[0], "Evacuate 10000 units of Common Metals to the starship.");

	// Phoenix Module
	SD.PhnxMod[0] = CreateCountTrigger(MapID::PhoenixModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.PhnxMod[1] = CreateVictoryCondition(SD.PhnxMod[0], "Launch the Phoenix Module.");

	// Orbital Package
	SD.OrbPack[0] = CreateCountTrigger(MapID::OrbitalPackage, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.OrbPack[1] = CreateVictoryCondition(SD.OrbPack[0], "Launch the Orbital Package.");

	// Stasis Systems
	SD.StasSys[0] = CreateCountTrigger(MapID::StasisSystems, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.StasSys[1] = CreateVictoryCondition(SD.StasSys[0], "Launch the Stasis Systems.");

	// Sensor Package
	SD.SnsPack[0] = CreateCountTrigger(MapID::SensorPackage, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.SnsPack[1] = CreateVictoryCondition(SD.SnsPack[0], "Launch the Sensor Package.");

	// Habitat Ring
	SD.HabRing[0] = CreateCountTrigger(MapID::HabitatRing, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.HabRing[1] = CreateVictoryCondition(SD.HabRing[0], "Launch the Habitat Ring.");

	// Command Module
	SD.CommMod[0] = CreateCountTrigger(MapID::CommandModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.CommMod[1] = CreateVictoryCondition(SD.CommMod[0], "Launch the Command Module.");

	// Fueling Systems
	SD.FuelSys[0] = CreateCountTrigger(MapID::FuelingSystems, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.FuelSys[1] = CreateVictoryCondition(SD.FuelSys[0], "Launch the Fueling Systems.");

	// Fusion Drive
	SD.FusDriv[0] = CreateCountTrigger(MapID::FusionDriveModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.FusDriv[1] = CreateVictoryCondition(SD.FusDriv[0], "Launch the Fusion Drive Module.");

	// Ion Drive
	SD.IonDriv[0] = CreateCountTrigger(MapID::IonDriveModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.IonDriv[1] = CreateVictoryCondition(SD.IonDriv[0], "Launch the Ion Drive Module.");

	// Skydock
	SD.Skydock[0] = CreateCountTrigger(MapID::Skydock, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.Skydock[1] = CreateVictoryCondition(SD.Skydock[0], "Place the Skydock in orbit.");
}
#else
void SetupVictoryConditions()
{
	// Evacuation Module explanation
	SD.EvacModEx[0] = CreateTimeTrigger(4, "CheckEvacModule_Everyone", false);
	SD.EvacModEx[1] = CreateTimeTrigger(4, "None", true, false);
	SD.EvacModEx[2] = CreateVictoryCondition(SD.EvacModEx[1], "All players must launch the Evacuation Module, but only the first one to do so requires 300 people.");

	// Evacuation Module
	//SD.EvacMod[0] = CreateCountTrigger(MapID::EvacuationModule, MapID::None, CompareMode::GreaterEqual, 1, "None", -1, true, true);
	SD.EvacMod[0] = CreateTimeTrigger(4, "None", true, false);
	SD.EvacMod[1] = CreateVictoryCondition(SD.EvacMod[0], "Evacuate at least 300 colonists to the starship.");
	SD.EvacMod[2] = CreateTimeTrigger(4, "CheckEvacModule", false);

	// Food Cargo
	//SD.FodCarg[0] = CreateCountTrigger(MapID::FoodCargo, MapID::None, CompareMode::GreaterEqual, 1, "ShareFoodCargo", -1, true, true);
	SD.FodCarg[0] = CreateTimeTrigger(4, "None", true, false);
	SD.FodCarg[1] = CreateVictoryCondition(SD.FodCarg[0], "Evacuate 30000 units of food to the starship.");
	SD.FodCarg[2] = CreateTimeTrigger(4, "CheckFoodCargo", false);

	// Rare Metals Cargo
	//SD.RarCarg[0] = CreateCountTrigger(MapID::RareMetalsCargo, MapID::None, CompareMode::GreaterEqual, 1, "ShareRareCargo", -1, true, true);
	SD.RarCarg[0] = CreateTimeTrigger(4, "None", true, false);
	SD.RarCarg[1] = CreateVictoryCondition(SD.RarCarg[0], "Evacuate 30000 units of Rare Metals to the starship.");
	SD.RarCarg[2] = CreateTimeTrigger(4, "CheckRareCargo", false);

	// Common Metals Cargo
	//SD.ComCarg[0] = CreateCountTrigger(MapID::CommonMetalsCargo, MapID::None, CompareMode::GreaterEqual, 1, "ShareCommonCargo", -1, true, true);
	SD.ComCarg[0] = CreateTimeTrigger(4, "None", true, false);
	SD.ComCarg[1] = CreateVictoryCondition(SD.ComCarg[0], "Evacuate 30000 units of Common Metals to the starship.");
	SD.ComCarg[2] = CreateTimeTrigger(4, "CheckCommonCargo", false);

	// Phoenix Module
	//SD.PhnxMod[0] = CreateCountTrigger(MapID::PhoenixModule, MapID::None, CompareMode::GreaterEqual, 1, "SharePhoenixModule", -1, true, true);
	SD.PhnxMod[0] = CreateTimeTrigger(4, "None", true, false);
	SD.PhnxMod[1] = CreateVictoryCondition(SD.PhnxMod[0], "Launch the Phoenix Module.");
	SD.PhnxMod[2] = CreateTimeTrigger(4, "CheckPhoenixModule", false);

	// Orbital Package
	//SD.OrbPack[0] = CreateCountTrigger(MapID::OrbitalPackage, MapID::None, CompareMode::GreaterEqual, 1, "ShareOrbitalPackage", -1, true, true);
	SD.OrbPack[0] = CreateTimeTrigger(4, "None", true, false);
	SD.OrbPack[1] = CreateVictoryCondition(SD.OrbPack[0], "Launch the Orbital Package.");
	SD.OrbPack[2] = CreateTimeTrigger(4, "CheckOrbitalPackage", false);

	// Stasis Systems
	//SD.StasSys[0] = CreateCountTrigger(MapID::StasisSystems, MapID::None, CompareMode::GreaterEqual, 1, "ShareStasisSystems", -1, true, true);
	SD.StasSys[0] = CreateTimeTrigger(4, "None", true, false);
	SD.StasSys[1] = CreateVictoryCondition(SD.StasSys[0], "Launch the Stasis Systems.");
	SD.StasSys[2] = CreateTimeTrigger(4, "CheckStasisSystems", false);

	// Sensor Package
	//SD.SnsPack[0] = CreateCountTrigger(MapID::SensorPackage, MapID::None, CompareMode::GreaterEqual, 1, "ShareSensorPackage", -1, true, true);
	SD.SnsPack[0] = CreateTimeTrigger(4, "None", true, false);
	SD.SnsPack[1] = CreateVictoryCondition(SD.SnsPack[0], "Launch the Sensor Package.");
	SD.SnsPack[2] = CreateTimeTrigger(4, "CheckSensorPackage", false);

	// Habitat Ring
	//SD.HabRing[0] = CreateCountTrigger(MapID::HabitatRing, MapID::None, CompareMode::GreaterEqual, 1, "ShareHabitatRing", -1, true, true);
	SD.HabRing[0] = CreateTimeTrigger(4, "None", true, false);
	SD.HabRing[1] = CreateVictoryCondition(SD.HabRing[0], "Launch the Habitat Ring.");
	SD.HabRing[2] = CreateTimeTrigger(4, "CheckHabitatRing", false);

	// Command Module
	//SD.CommMod[0] = CreateCountTrigger(MapID::CommandModule, MapID::None, CompareMode::GreaterEqual, 1, "ShareCommandModule", -1, true, true);
	SD.CommMod[0] = CreateTimeTrigger(4, "None", true, false);
	SD.CommMod[1] = CreateVictoryCondition(SD.CommMod[0], "Launch the Command Module.");
	SD.CommMod[2] = CreateTimeTrigger(4, "CheckCommandModule", false);

	// Fueling Systems
	//SD.FuelSys[0] = CreateCountTrigger(MapID::FuelingSystems, MapID::None, CompareMode::GreaterEqual, 1, "ShareFuelingSystems", -1, true, true);
	SD.FuelSys[0] = CreateTimeTrigger(4, "None", true, false);
	SD.FuelSys[1] = CreateVictoryCondition(SD.FuelSys[0], "Launch the Fueling Systems.");
	SD.FuelSys[2] = CreateTimeTrigger(4, "CheckFuelingSystems", false);

	// Fusion Drive
	//SD.FusDriv[0] = CreateCountTrigger(MapID::FusionDriveModule, MapID::None, CompareMode::GreaterEqual, 1, "ShareFusionDrive", -1, true, true);
	SD.FusDriv[0] = CreateTimeTrigger(4, "None", true, false);
	SD.FusDriv[1] = CreateVictoryCondition(SD.FusDriv[0], "Launch the Fusion Drive Module.");
	SD.FusDriv[2] = CreateTimeTrigger(4, "CheckFusionDrive", false);

	// Ion Drive
	//SD.IonDriv[0] = CreateCountTrigger(MapID::IonDriveModule, MapID::None, CompareMode::GreaterEqual, 1, "ShareIonDrive", -1, true, true);
	SD.IonDriv[0] = CreateTimeTrigger(4, "None", true, false);
	SD.IonDriv[1] = CreateVictoryCondition(SD.IonDriv[0], "Launch the Ion Drive Module.");
	SD.IonDriv[2] = CreateTimeTrigger(4, "CheckIonDrive", false);

	// Skydock
	//SD.Skydock[0] = CreateCountTrigger(MapID::Skydock, MapID::None, CompareMode::GreaterEqual, 1, "ShareSkydock", -1, true, true);
	//SD.Skydock[0].id_ = CreateStarshipPartTrigger((int)MapID::Skydock, "ShareSkydock");
	SD.Skydock[0] = CreateTimeTrigger(4, "None", true, false);
	SD.Skydock[1] = CreateVictoryCondition(SD.Skydock[0], "Place the Skydock in orbit.");
	SD.Skydock[2] = CreateTimeTrigger(4, "CheckSkydock", false);

	// Not a victory condition, but might as well set it up here
	//SD.Edward = CreateCountTrigger(MapID::EDWARDSatellite, MapID::None, CompareMode::GreaterEqual, 1, "ShareEdwardSat", -1, true, true);
	SD.Edward = CreateTimeTrigger(4, "CheckEdwardSat", false);

	// Explanation
	SD.TutVC[0] = CreateTimeTrigger(0, "None");
	SD.TutVC[2] = CreateVictoryCondition(SD.TutVC[0], "Starship modules are more expensive than usual, but are shared across the team.");
	SD.TutVC[1] = CreateVictoryCondition(SD.TutVC[0], "Collaborate with your allies to build the starship while defending against attacks and the Blight.");
}
#endif

void SetupDefeatConditions()
{
	SD.Defeat[0] = CreateTimeTrigger(8, "CheckDefeat", false, true);
	SD.Defeat[1] = CreateFailureCondition(SD.Defeat[0], false);
}

void SetupMiningBeacons()
{
	// There used to be more variety in the mining beacons, but having a bunch of 3 bars made the map too easy.
	// What the mine used to be is written in a comment on the same line (eg. // 3 means the mine used to be a 3 bar)
	
	// Common Ore Mines
	Game::CreateMine(GameMap::At(132, 10), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(103, 12), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(83, 13), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(126, 33), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(50, 44), MineType::CommonOre, OreYield::Bar1, OreVariant::High);
	Game::CreateMine(GameMap::At(56, 57), MineType::CommonOre, OreYield::Bar1, OreVariant::High);
	Game::CreateMine(GameMap::At(80, 58), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(153, 65), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(125, 68), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(172, 79), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(157, 96), MineType::CommonOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(116, 109), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(81, 115), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(99, 119), MineType::CommonOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(240, 8), MineType::CommonOre, OreYield::Bar3, OreVariant::High);	// AI north base
	Game::CreateMine(GameMap::At(179, 10), MineType::CommonOre, OreYield::Bar3, OreVariant::High);	// AI north base extra

	// Rare Ore Mines
	//Game::CreateMine(GameMap::At(114, 22), MineType::RareOre, OreYield::Bar1, OreVariant::High);  // 3 (changed the map, this is now in a cliff)
	Game::CreateMine(GameMap::At(99, 23), MineType::RareOre, OreYield::Bar1, OreVariant::Mid);		// 2
	Game::CreateMine(GameMap::At(149, 35), MineType::RareOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(119, 48), MineType::RareOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(41, 55), MineType::RareOre, OreYield::Bar1);
	Game::CreateMine(GameMap::At(185, 58), MineType::RareOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(98, 65), MineType::RareOre, OreYield::Bar1, OreVariant::Mid);		// 2
	Game::CreateMine(GameMap::At(154, 77), MineType::RareOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(77, 77), MineType::RareOre, OreYield::Bar1, OreVariant::Mid);		// 2
	Game::CreateMine(GameMap::At(124, 86), MineType::RareOre, OreYield::Bar1, OreVariant::Mid);		// 2
	Game::CreateMine(GameMap::At(63, 92), MineType::RareOre, OreYield::Bar1);
	Game::CreateMine(GameMap::At(93, 106), MineType::RareOre, OreYield::Bar1, OreVariant::High);	// 3
	Game::CreateMine(GameMap::At(139, 119), MineType::RareOre, OreYield::Bar1, OreVariant::Mid);	// 2
	Game::CreateMine(GameMap::At(210, 9), MineType::RareOre, OreYield::Bar3, OreVariant::High);		// AI north base
	Game::CreateMine(GameMap::At(190, 25), MineType::RareOre, OreYield::Bar2, OreVariant::High);	// AI north base extra

	// Fumaroles
	Game::CreateMine(GameMap::At(65, 3), MineType::Fumarole);
	Game::CreateMine(GameMap::At(5, 21), MineType::Fumarole);
	Game::CreateMine(GameMap::At(60, 24), MineType::Fumarole);
	Game::CreateMine(GameMap::At(55, 36), MineType::Fumarole);
	Game::CreateMine(GameMap::At(4, 45), MineType::Fumarole);
	Game::CreateMine(GameMap::At(48, 68), MineType::Fumarole);
	Game::CreateMine(GameMap::At(69, 83), MineType::Fumarole);
	Game::CreateMine(GameMap::At(69, 104), MineType::Fumarole);
	Game::CreateMine(GameMap::At(67, 124), MineType::Fumarole);
	Game::CreateMine(GameMap::At(248, 6), MineType::Fumarole);
	Game::CreateMine(GameMap::At(246, 17), MineType::Fumarole);
}
