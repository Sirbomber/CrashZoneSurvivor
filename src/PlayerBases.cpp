#include <Tethys\API\API.h>
#include "MissionSetup.h"
#include "OP2DLL.h"

using namespace Tethys;
using namespace TethysAPI;

// Randomizing Lists (stolen from OP2Helper)
// Note: This function creates a random permutation of a given list.
//		 All permutations are equally likely to be generated.
// Note: Using these functions requires having a preset list of possible
//		 values or locations. This allows more control than having things
//		 spread all over the map completely random but still allows things
//		 to vary each time the level is played.
// Note: Uses TethysGame::GetRand();
template <class ListItemType>
void RandomizeList(int numItems, ListItemType list[])
{
	int next;
	ListItemType temp;

	// Randomly reorder the list (backwards)
	for (numItems--; numItems; numItems--)
	{
		// Determine which of the remaining locations to place next in the list
		next = Game::GetRand(numItems + 1);
		// Swap current item with next item
		temp = list[numItems];
		list[numItems] = list[next];
		list[next] = temp;
	}
}
#define numof(array) (sizeof(array)/sizeof(array[0]))
#define autosize(array) numof(array), array

void SetupPlayer(int pId)
{
	for (int i = 0; i < Game::NumHumans(); i++)
	{
		if (i != pId)
		{
			Player[pId].AllyWith(i);
		}
	}

	switch (Player[pId].GetDifficulty())
	{
	case DifficultyLevel::Easy:
		Player[pId].SetKids(22);
		Player[pId].SetWorkers(32);
		Player[pId].SetScientists(21);
		Player[pId].SetCommonOre(2000);
		Player[pId].SetFoodStored(2700);
		Player[pId].MarkResearchComplete(3304);		// Offspring Enhancement (given since players start with a Nursery kit anyways)
		Player[pId].MarkResearchComplete(3305);		// Research Training Programs
		Player[pId].MarkResearchComplete(3405);		// Metallogeny
		SD.difficultyLevel += 1;
		break;
	case DifficultyLevel::Normal:
		Player[pId].SetKids(18);
		Player[pId].SetWorkers(28);
		Player[pId].SetScientists(19);
		Player[pId].SetCommonOre(1700);
		Player[pId].SetFoodStored(2300);
		Player[pId].MarkResearchComplete(3304);		// Offspring Enhancement (given since players start with a Nursery kit anyways)
		SD.difficultyLevel += 2;
		break;
	default:
		Player[pId].SetKids(20);
		Player[pId].SetWorkers(24);
		Player[pId].SetScientists(15);
		Player[pId].SetCommonOre(1600);
		Player[pId].SetFoodStored(1900);
		SD.difficultyLevel += 3;
		break;
	}

	Player[pId].MarkResearchComplete(12002);	// Wall HP upgrade enabler
	Player[pId].MarkResearchComplete(12003);	// Dual-turret Panthers enabler
	//Player[pId].MarkResearchComplete(12005);	// Microbe Armor enabler
}

void SetFactoryCargo(Unit sf, DifficultyLevel diff)
{
	switch (diff)
	{
	case DifficultyLevel::Easy:
		sf.SetFactoryCargo(0, MapID::CommandCenter);
		sf.SetFactoryCargo(1, MapID::CommonOreSmelter);
		sf.SetFactoryCargo(2, MapID::Nursery);
		sf.SetFactoryCargo(3, MapID::Agridome);
		sf.SetFactoryCargo(4, MapID::Residence);
		break;
	case DifficultyLevel::Normal:
		sf.SetFactoryCargo(0, MapID::Nursery);
		sf.SetFactoryCargo(1, MapID::Agridome);
		sf.SetFactoryCargo(2, MapID::Residence);
		break;
	default:
		sf.SetFactoryCargo(0, MapID::Agridome);
		sf.SetFactoryCargo(1, MapID::Residence);
		break;
	}
}

void DoInitialVehicles(int pId, Location at)
{
	MapID mWpn = MapID::RailGun,
		eWpn = MapID::Laser;
	if (Player[pId].IsPlymouth())
	{
		mWpn = MapID::RPG;
		eWpn = MapID::Microwave;
	}

	Unit u;
	switch (Game::InitialUnits())
	{
	case 0xF:
		// TEST!
		Game::CreateUnit(MapID::ConVec, Location(at.x - 2, at.y), pId, MapID::Spaceport);
		Game::CreateUnit(MapID::ConVec, Location(at.x - 2, at.y + 1), pId, MapID::RareOreSmelter);
		u = Game::CreateUnit(MapID::CargoTruck, Location(at.x - 4, at.y), pId);
		u.SetCargo(CargoType::RareMetal, 4000);
		Player[pId].SetTechLevel(13);
		break;
	case 12:
		Game::CreateUnit(MapID::CargoTruck, Location(at.x + 5, at.y + 1), pId);
	case 11:
		Game::CreateUnit(MapID::CargoTruck, Location(at.x + 4, at.y + 1), pId);
	case 10:
		Game::CreateUnit(MapID::ConVec, Location(at.x + 3, at.y + 1), pId, MapID::Agridome);
	case 9:
		Game::CreateUnit(MapID::ConVec, Location(at.x + 2, at.y + 1), pId, MapID::Residence);
	case 8:
		Game::CreateUnit(MapID::Earthworker, Location(at.x + 1, at.y + 1), pId);
	case 7:
		Game::CreateUnit(MapID::RoboMiner, Location(at.x, at.y + 1), pId);
	case 6:
		Game::CreateUnit(MapID::Panther, Location(at.x + 5, at.y), pId, eWpn);
	case 5:
		Game::CreateUnit(MapID::Panther, Location(at.x + 4, at.y), pId, eWpn);
	case 4:
		u = Game::CreateUnit(MapID::ConVec, Location(at.x + 3, at.y), pId);
		u.SetCargo(MapID::GuardPost, mWpn);
	case 3:
		u = Game::CreateUnit(MapID::ConVec, Location(at.x + 2, at.y), pId);
		u.SetCargo(MapID::GuardPost, mWpn);
	case 2:
		u = Game::CreateUnit(MapID::CargoTruck, Location(at.x+1, at.y), pId);
		u.SetCargo(CargoType::CommonMetal, 1000);
	case 1:
		u = Game::CreateUnit(MapID::CargoTruck, at, pId);
		u.SetCargo(CargoType::CommonMetal, 1000);
	default:
		break;
	}
}

void SetupPlayerBase1(int pId)
{
	SetupPlayer(pId);
	Player[pId].CenterViewOn(GameMap::At(16, 16));

	Unit u, s, m;

	// Structures
	Game::CreateMine(GameMap::At(39, 10), MineType::CommonOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateMine(GameMap::At(51, 15), MineType::RareOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(16, 16), pId);
	u = Game::CreateUnit(MapID::StructureFactory, GameMap::At(17, 6), pId);
	SetFactoryCargo(u, Player[pId].GetDifficulty());
	s = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(27, 6), pId);
	m = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(39, 10), pId);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(49, 5), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(26, 16), pId);
	Game::CreateUnit(MapID::BasicLab, GameMap::At(11, 16), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(11, 11), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(11, 6), pId);

	// Vehicles
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(31, 7), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(33, 7), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(32, 8), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	Game::CreateUnit(MapID::ConVec, GameMap::At(17, 9), pId);
	Game::CreateUnit(MapID::ConVec, GameMap::At(17, 11), pId);
	Game::CreateUnit(MapID::Earthworker, GameMap::At(22, 14), pId);
	Game::CreateUnit(MapID::RoboSurveyor, GameMap::At(20, 14), pId);
	Game::CreateUnit(MapID::RoboDozer, GameMap::At(21, 15), pId);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(19, 16), GameMap::At(24, 16)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(27, 9), GameMap::At(27, 14)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(17, 9), GameMap::At(17, 14)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(13, 6), GameMap::At(14, 6)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(20, 6), GameMap::At(24, 6)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(11, 8), GameMap::At(11, 9)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(11, 13), GameMap::At(11, 14)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(13, 16), GameMap::At(14, 16)));

	DoInitialVehicles(pId, GameMap::At(20, 19));
}

void SetupPlayerBase2(int pId)
{
	SetupPlayer(pId);
	Player[pId].CenterViewOn(GameMap::At(19, 36));

	Unit u, s, m;

	// Structures
	Game::CreateMine(GameMap::At(39, 33), MineType::CommonOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateMine(GameMap::At(53, 28), MineType::RareOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(19, 36), pId);
	u = Game::CreateUnit(MapID::StructureFactory, GameMap::At(11, 36), pId);
	SetFactoryCargo(u, Player[pId].GetDifficulty());
	s = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(28, 35), pId);
	m = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(39, 33), pId);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(4, 28), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(19, 30), pId);
	Game::CreateUnit(MapID::BasicLab, GameMap::At(20, 42), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(12, 30), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(27, 30), pId);

	// Vehicles
	Game::CreateUnit(MapID::ConVec, GameMap::At(10, 39), pId);
	Game::CreateUnit(MapID::ConVec, GameMap::At(12, 39), pId);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(33, 37), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(32, 38), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(31, 39), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	Game::CreateUnit(MapID::RoboDozer, GameMap::At(20, 32), pId);
	Game::CreateUnit(MapID::Earthworker, GameMap::At(18, 32), pId);
	Game::CreateUnit(MapID::RoboSurveyor, GameMap::At(16, 32), pId);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(14, 36), GameMap::At(17, 36)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(12, 32), GameMap::At(12, 34)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(14, 30), GameMap::At(17, 30)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(19, 32), GameMap::At(19, 34)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(19, 38), GameMap::At(19, 40)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(22, 36), GameMap::At(25, 36)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(22, 30), GameMap::At(25, 30)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(27, 32), GameMap::At(27, 33)));

	DoInitialVehicles(pId, GameMap::At(25, 41));
}

void SetupPlayerBase3(int pId)
{
	SetupPlayer(pId);
	Player[pId].CenterViewOn(GameMap::At(17, 58));

	Unit u, s, m;

	// Structures
	Game::CreateMine(GameMap::At(29, 75), MineType::CommonOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateMine(GameMap::At(10, 75), MineType::RareOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(17, 58), pId);
	u = Game::CreateUnit(MapID::StructureFactory, GameMap::At(11, 57), pId);
	SetFactoryCargo(u, Player[pId].GetDifficulty());
	s = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(25, 64), pId);
	m = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(29, 75), pId);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(6, 62), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(17, 64), pId);
	Game::CreateUnit(MapID::BasicLab, GameMap::At(24, 58), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(24, 52), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(18, 52), pId);

	// Vehicles
	Game::CreateUnit(MapID::ConVec, GameMap::At(11, 59), pId);
	Game::CreateUnit(MapID::ConVec, GameMap::At(11, 60), pId);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(26, 67), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(26, 68), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(26, 69), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	Game::CreateUnit(MapID::RoboSurveyor, GameMap::At(14, 62), pId);
	Game::CreateUnit(MapID::RoboDozer, GameMap::At(13, 63), pId);
	Game::CreateUnit(MapID::Earthworker, GameMap::At(12, 64), pId);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(14, 57), GameMap::At(15, 57)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(20, 58), GameMap::At(22, 58)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(18, 54), GameMap::At(18, 56)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(24, 54), GameMap::At(24, 56)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(17, 60), GameMap::At(17, 62)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(24, 60), GameMap::At(24, 62)));

	DoInitialVehicles(pId, GameMap::At(7, 51));
}

void SetupPlayerBase4(int pId)
{
	SetupPlayer(pId);
	Player[pId].CenterViewOn(GameMap::At(18, 91));

	Unit u, s, m;

	// Structures
	Game::CreateMine(GameMap::At(46, 88), MineType::CommonOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateMine(GameMap::At(6, 91), MineType::RareOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(18, 91), pId);
	u = Game::CreateUnit(MapID::StructureFactory, GameMap::At(27, 90), pId);
	SetFactoryCargo(u, Player[pId].GetDifficulty());
	s = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(35, 90), pId);
	m = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(46, 88), pId);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(51, 98), pId);
	Game::CreateUnit(MapID::BasicLab, GameMap::At(36, 97), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(18, 97), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(26, 97), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(26, 103), pId);

	// Vehicles
	Game::CreateUnit(MapID::ConVec, GameMap::At(26, 93), pId);
	Game::CreateUnit(MapID::ConVec, GameMap::At(28, 93), pId);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(39, 90), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(38, 91), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(39, 92), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	Game::CreateUnit(MapID::Earthworker, GameMap::At(29, 98), pId);
	Game::CreateUnit(MapID::RoboDozer, GameMap::At(30, 99), pId);
	Game::CreateUnit(MapID::RoboSurveyor, GameMap::At(31, 100), pId);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(21, 91), GameMap::At(24, 91)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(18, 93), GameMap::At(18, 95)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(30, 90), GameMap::At(32, 90)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(21, 97), GameMap::At(24, 97)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(26, 99), GameMap::At(26, 101)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(21, 97), GameMap::At(24, 97)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(28, 97), GameMap::At(34, 97)));

	DoInitialVehicles(pId, GameMap::At(14, 100));
}

void SetupPlayerBase5(int pId)
{
	SetupPlayer(pId);
	Player[pId].CenterViewOn(GameMap::At(40, 120));

	Unit u, s, m;

	// Structures
	Game::CreateMine(GameMap::At(52, 111), MineType::CommonOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateMine(GameMap::At(10, 118), MineType::RareOre, OreYield::Bar1, OreVariant::Low);
	Game::CreateUnit(MapID::CommandCenter, GameMap::At(40, 120), pId);
	u = Game::CreateUnit(MapID::StructureFactory, GameMap::At(33, 120), pId);
	SetFactoryCargo(u, Player[pId].GetDifficulty());
	s = Game::CreateUnit(MapID::CommonOreSmelter, GameMap::At(41, 113), pId);
	m = Game::CreateUnit(MapID::CommonOreMine, GameMap::At(52, 111), pId);
	Game::CreateUnit(MapID::Tokamak, GameMap::At(58, 124), pId);
	Game::CreateUnit(MapID::BasicLab, GameMap::At(26, 114), pId);
	Game::CreateUnit(MapID::Agridome, GameMap::At(25, 120), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(29, 126), pId);
	Game::CreateUnit(MapID::Residence, GameMap::At(37, 126), pId);

	// Vehicles
	Game::CreateUnit(MapID::ConVec, GameMap::At(32, 123), pId);
	Game::CreateUnit(MapID::ConVec, GameMap::At(34, 123), pId);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(45, 114), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(46, 115), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	u = Game::CreateUnit(MapID::CargoTruck, GameMap::At(45, 116), pId);
	DoOreHauling(m.id_, s.id_, u.id_);
	Game::CreateUnit(MapID::RoboSurveyor, GameMap::At(32, 115), pId);
	Game::CreateUnit(MapID::RoboDozer, GameMap::At(33, 114), pId);
	Game::CreateUnit(MapID::Earthworker, GameMap::At(31, 114), pId);

	// Tubes
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(36, 120), GameMap::At(38, 120)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(41, 116), GameMap::At(41, 118)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(28, 120), GameMap::At(30, 120)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(33, 123), GameMap::At(33, 125)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(31, 126), GameMap::At(35, 126)));
	Game::CreateWallOrTube(MapID::Tube, MapRect(GameMap::At(26, 115), GameMap::At(26, 118)));

	DoInitialVehicles(pId, GameMap::At(47, 119));
}

void DoRandomBases()
{
#ifdef _COLONY_EDEN
	SetupPlayerBase4(0);
#elifdef _COLONY_PLYMOUTH
	SetupPlayerBase2(0);
#else
	int i[5] = { 0, 1, 2, 3, 4 };
	RandomizeList(autosize(i));

	// Create bases - check to make sure owner is active first!
	if (Player[i[0]].IsHuman())
	{
		SetupPlayerBase1(i[0]);
	}

	if (Player[i[1]].IsHuman())
	{
		SetupPlayerBase2(i[1]);
	}

	if (Player[i[2]].IsHuman())
	{
		SetupPlayerBase3(i[2]);
	}

	if (Player[i[3]].IsHuman())
	{
		SetupPlayerBase4(i[3]);
	}

	if (Player[i[4]].IsHuman())
	{
		SetupPlayerBase5(i[4]);
	}
#endif
}