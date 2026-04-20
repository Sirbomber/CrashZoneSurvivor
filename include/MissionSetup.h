#pragma once

#include <Tethys\API\API.h>
#include <DisasterCreator\DisasterCreator.h>

using namespace Tethys;
using namespace TethysAPI;

void SetupMission();
void SetupMiningBeacons();
void DoRandomBases();

void SetupSpaceProgramObjective();
void SetupVictoryConditions();
void SetupDefeatConditions();

void EvacModulePatchAgain();

const int MAX_REPAIR = 7;
const int MAX_EXPAND = 10;
const int NUM_EVAC_UNITS = 30;

struct RepairData
{
	Unit repairingUnit,
		unitToRepair;
};

enum EvacState
{
	Wait = 0,
	WaitToLoad,
	LoadCargo,
	HeadToNewBase,
	AtNewBase
};

struct EvacUnit
{
	Unit u;
	EvacState state = EvacState::Wait;
	union c
	{
		MapID convec;
		CargoType truck;
	} cargo;
	Location destination;
};

struct AiData
{
	int pId;
	BuildingGroup SF, EW, VF[3], Repair;
	MiningGroup Common[3], Rare[3];
	FightGroup Staging, Defense, Attacking;
	RepairData RepairList[MAX_REPAIR];
	Trigger Expand[MAX_EXPAND];
	Trigger RepairCheck;
	Trigger StatusCheck;
	int attackNum = -1;		// -1 = base does not exist or is dead; 0 = base should not produce combat units without external stimulus; 1+ = attack wave counter
	int nextAttackTick = INT_MAX;
	Unit special[3];
	EvacUnit evac[NUM_EVAC_UNITS];
};

struct SaveData
{
	Unit Lab;
	Unit testUnit;
	Trigger testTrigger;

	Trigger Setup,
		CheckLab,

		TutVC[5],	// Tutorial/explanation stuff
		Skydock[3],
		IonDriv[3],
		FusDriv[3],
		FuelSys[3],
		CommMod[3],
		HabRing[3],
		SnsPack[3],
		StasSys[3],
		OrbPack[3],
		PhnxMod[3],
		ComCarg[3],
		RarCarg[3],
		FodCarg[3],
		EvacMod[3],
		EvacModEx[3],
		Edward,			// Not a victory condition

		Defeat[2];
	bool hasEvaced[6] = { false };
	bool evacModuleRepatched = false;

	DisasterCreator DC;

	AiData AiBase;
	int numEvacUnits = 0;

	Trigger DisasterSettings;
	int BlightStep = 0;

	Trigger Pe_ShareMicrobeWallUpgrade,
		Pe_ShareLavaWallUpgrade;

	Trigger InfectedTanks;

	int difficultyLevel = 0;	// Mission difficulty, based on # of players and their difficulty/resource setting.  Minimum of 1 (1 player on easy).  Maximum of 15 (5 players on hard).
};

extern SaveData SD;
