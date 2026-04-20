#include <windows.h>
#include <string>

#include "MissionSetup.h"
#include "AI.h"
#include "OP2DLL.h"

#include "Patches\Patcher.h"
#include "Patches\Patches.h"
#include "Patches\DIRTRepair.h"
#include "Patches\Cutscene.h"
#include "Patches\Util.h"

HINSTANCE hInstDLL = NULL;

#define _STARSHIPDEBUG

#ifdef _COLONY_EDEN
EXPORT_OP2_MISSION_SCRIPT("Survivor - Eden, Dead Zone", TethysAPI::MissionType::Colony, 2, "SurvivorCrashZone.map", "survtech.txt", 12, false);
#elifdef _COLONY_PLYMOUTH
EXPORT_OP2_MISSION_SCRIPT("Survivor - Plymouth, Dead Zone", TethysAPI::MissionType::Colony, 2, "SurvivorCrashZone.map", "survtech.txt", 12, false);
#else
EXPORT_OP2_MISSION_SCRIPT("5P, SRV, 'Dead Zone'", TethysAPI::MissionType::SpaceRace, 5, "SurvivorCrashZone.map", "survtech.txt", 12, false, { 1 });
#endif

bool APIENTRY DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	static unsigned char* jmpLoc;
	static DWORD oldGameLoopProtection;
	static DWORD _op2BaseOffset;

	if (fdwReason == DLL_PROCESS_ATTACH) {
		g_hInst = hinstDLL; // Save the DLL's base address

		bool result = ToggleHFL(true);
		result = result && SetBlightPatch(true);
		result = result && SetStructureDamagePatches(true);
		result = result && SetMissilePatches(true);
#ifndef _COLONY
		result = result && SetStarshipCostPatch(300, 30000);
#endif
		//result = result && SetNukePatch(true);
		if (result == false) {
			return FALSE;
		}
		AttachConsole(ATTACH_PARENT_PROCESS);
	}
	else if (fdwReason == DLL_PROCESS_DETACH)
	{
		SetBlightPatch(false);
		SetStructureDamagePatches(false);
#ifndef _COLONY
		SetStarshipCostPatch(0, 0);
#endif
		SetMissionEndHook(false);
		SetMissilePatches(false);
		//SetNukePatch(false);
		ToggleHFL(false);
	}

	return true;
}

SaveData SD;

MISSION_API int InitProc()
{
#ifdef _COLONY_EDEN
	Player[0].GoEden();
	Player[0].SetColor(PlayerColor::Red);
	Player[1].SetColor(PlayerColor::Green);
#elifdef _COLONY_PLYMOUTH
	Player[0].GoPlymouth();
	Player[0].SetColor(PlayerColor::Yellow);
	Player[1].SetColor(PlayerColor::Green);
#endif

	bool patchSuccess = false;
	if (Player[Game::LocalPlayer()].IsEden())
	{
		patchSuccess = SetMissionEndHook(true, "MEF.AVI", "MEBL.AVI");
	}
	else
	{
		patchSuccess = SetMissionEndHook(true, "MPF.AVI", "MEBL.AVI");
	}
	if (!patchSuccess)
	{
		return 1;
	}

	// Test
	//Game::GetImpl()->gameStartInfo_.startupFlags.numInitialVehicles = 0xF;

	SetupMission();
	SetupMiningBeacons();
	
	SetupVictoryConditions();
	SetupDefeatConditions();
	SetupAi(Game::NumHumans());

	// Enable DIRT Repair
	SetupDirtRepair();

#ifndef _COLONY
	// Make starship modules and rockets really expensive (copied from CCF2)
	for (int i = MapID::IonDriveModule; i <= MapID::EMPMissile; ++i) {
		if (auto* const pMoType = Tethys::MapObjectType::GetInstance(i);  pMoType != nullptr) {
			for (auto& stats : pMoType->playerStats_) {
				stats.commonCost *= 3;
				stats.rareCost *= 3;
				stats.buildTime *= 3;
			}
		}
	}
#endif

	SD.InfectedTanks = CreateTimeTrigger(10 * 4, "FindInfectedTankTargets", false, true);
	for (int i = 0; i < Game::NumPlayers(); i++)
	{
		SD.hasEvaced[i] = false;
	}

	// Ore debugging
#ifdef _OREDEBUG
	Player[0].MarkResearchComplete(5110);
	for (auto i : PlayerVehicleEnum(6))
	{
		if (i.GetType() == MapID::MiningBeacon)
		{
			i.SetSurveyed();
		}
	}
#endif

	// Starship module sharing debugging
#ifdef _STARSHIPDEBUG
	Player[0].SetTechLevel(13);
	//Player[1].SetTechLevel(7);
	for (int i = (int)MapID::IonDriveModule; i < (int)MapID::RareMetalsCargo; ++i)
	{
		GiveStarshipPart(0, i);
		GiveStarshipPart(1, i);
	}
	Unit u;
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(86, 31), 0);
	u = Game::CreateUnit(MapID::Spaceport, GameMap::At(85, 35), 0);
	Game::CreateUnit(MapID::RareOreSmelter, GameMap::At(80, 35), 0);
	u.SetRocketOnPad(MapID::RLV, MapID::EvacuationModule);
	u.SetFactoryCargo(0, MapID::CommonMetalsCargo);
	u.SetFactoryCargo(1, MapID::RareMetalsCargo);
	u.SetFactoryCargo(2, MapID::FoodCargo);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(93, 31), 1);
	u = Game::CreateUnit(MapID::Spaceport, GameMap::At(94, 35), 1);
	Game::CreateUnit(MapID::RareOreSmelter, GameMap::At(100, 35), 1);
	u.SetRocketOnPad(MapID::RLV, MapID::EvacuationModule);
	u.SetFactoryCargo(0, MapID::CommonMetalsCargo);
	u.SetFactoryCargo(1, MapID::RareMetalsCargo);
	u.SetFactoryCargo(2, MapID::FoodCargo);
	Player[0].SetCommonOre(10000);
	Player[0].SetRareOre(10000);
	Player[0].SetFoodStored(20000);
	Player[0].SetScientists(300);
	Player[1].SetCommonOre(10000);
	Player[1].SetRareOre(10000);
	Player[1].SetFoodStored(20000);
	//Player[1].SetScientists(300);
#endif

	return 1;
}

MISSION_API void AIProc() 
{
	for (int i = 0; i < Game::NumPlayers(); ++i)
	{
		BlightInfectionProc(i);
	}
}

MISSION_API void GetSaveRegions(SaveRegion* pSave)
{
	pSave->pData = &SD;
	pSave->size = sizeof(SD);
}

MISSION_API void OnCreateUnit(const TethysAPI::OnCreateUnitArgs& args)
{
	Unit u = args.unit;
	// Dual-turret Panther check
	if (u.GetType() == MapID::Panther && Player[u.GetOwner()].HasTechnology(8202))
	{
		u.SetFlag(MoFlagDoubleFireRate, true);
	}
}

#ifndef _COLONY
// After at least one person has launched a "full" evacuation module, patch it again so that it only requires 1 person to launch.
// This will allow all remaining players to launch with whatever population they have left.
// Note: There's a separate trigger that deletes the player's entire population once they have an Evacuation Module in orbit to
// maintain the illusion that they evacuated their colonists to the starship.
void EvacModulePatchAgain()
{
	SetStarshipCostPatch(1, 30000);
}
#endif