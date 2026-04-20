#include <Tethys/API/API.h>
#include "MissionSetup.h"
#include "OP2DLL.h"
#include <string>

// ---------------------------------------------
// Mission initialization + objectives callbacks

MISSION_API void DelayedSetup()
{
	// Free morale if MS disabled
	if (!Game::UsesMorale())
	{
		Game::FreeMoraleLevel(-1);
	}

	// Turn on disasters
	SD.DC.SetDisasterTypeWeight(disType::disQuake, 30);
	SD.DC.SetDisasterTypeWeight(disType::disStorm, 60);
	SD.DC.SetDisasterTypeWeight(disType::disNone, 10);
	SD.Setup.Destroy();
}

MISSION_API void CheckDefeat()
{
	int numFailedHumans = 0;
	for (int i = 0; i < Game::NumHumans(); i++)
	{
		// Abort if evac module deployed
		if (PlayerHasStarshipPart(i, MapID::EvacuationModule))
		{
			return;
		}

		// Population check
		if (Player[i].GetKids() == 0
			&& Player[i].GetWorkers() == 0
			&& Player[i].GetScientists() == 0)
		{
			numFailedHumans++;
			continue;
		}

		// CC check
		bool hasCC = false;

		// Check for a living Command Center, a Structure Factory with a CC kit, or a Garage loaded with a ConVec loaded with a CC kit
		for (Unit u : PlayerBuildingEnum(i))
		{
			if (u.IsLive() && u.GetCommand() != CommandType::UnDevelop && !u.IsInfected())
			{
				if (u.GetType() == MapID::CommandCenter)
				{
					hasCC = true;
					break;
				}
				else if (u.GetType() == MapID::StructureFactory)
				{
					for (int i = 0; i < 6; i++)
					{
						if (u.GetFactoryCargo(i).unitType == MapID::CommandCenter)
						{
							hasCC = true;
							break;
						}
					}
					if (hasCC)
					{
						break;
					}
				}
				else if (u.GetType() == MapID::Garage)
				{
					for (int i = 0; i < 6; ++i)
					{
						if (u.GetUnitInGarage(i).GetType() == MapID::ConVec)
						{
							Building b;
							b.index_ = u.GetMapObject()->index_;
							if (b.cargoBayCargoOrWeapon_[i] == MapID::CommandCenter)
							{
								hasCC = true;
								break;
							}
						}
					}
					if (hasCC)
					{
						break;
					}
				}
			}
		}

		// Check for a ConVec with a CC kit
		if (!hasCC)
		{
			for (Unit u : PlayerVehicleEnum(i, MapID::ConVec))
			{
				if (u.GetConVecCargo().unitType == MapID::CommandCenter)
				{
					hasCC = true;
					break;
				}
			}
		}

		if (!hasCC)
		{
			numFailedHumans++;
		}
	}

	if (numFailedHumans == Game::NumHumans())
	{
		Trigger MissionFailed = CreateTimeTrigger(1, "None");
		CreateFailureCondition(MissionFailed);
	}
}

// ---------------------------------------------
// Disaster + volcano callbacks and data

// Trigger callback used to process disaster logic.
MISSION_API void DisasterCreator_Callback()
{
	SD.DC.RollRandom();
	SD.DC.CheckVolcanoes();
}

MISSION_API void UpgradeDisasters1()
{
	SD.DC.EnableDisaster(disType::disVortex);
	SD.DC.EnableDisaster(disType::disMeteor);

	SD.DC.SetDisasterTypeWeight(disType::disQuake, 25);
	SD.DC.SetDisasterTypeWeight(disType::disStorm, 40);
	SD.DC.SetDisasterTypeWeight(disType::disMeteor, 20);
	SD.DC.SetDisasterTypeWeight(disType::disVortex, 10);
	SD.DC.SetDisasterTypeWeight(disType::disNone, 5);
	SD.DC.SetDisasterPowerWeight(disPower::pwrLow, 90);
	SD.DC.SetDisasterPowerWeight(disPower::pwrMedium, 10);

	SD.DisasterSettings.Destroy();
	SD.DisasterSettings = CreateTimeTrigger(21000, "UpgradeDisasters2");
}

MISSION_API void UpgradeDisasters2()
{
	SD.DC.SetDisasterPowerWeight(disPower::pwrLow, 85);
	SD.DC.SetDisasterPowerWeight(disPower::pwrMedium, 5);
	SD.DC.SetMinimumWait(2975);

	SD.DisasterSettings.Destroy();
	SD.DisasterSettings = CreateTimeTrigger(23000, "UpgradeDisasters3");
}

MISSION_API void UpgradeDisasters3()
{
	SD.DC.SetDisasterPowerWeight(disPower::pwrLow, 60);
	SD.DC.SetDisasterPowerWeight(disPower::pwrMedium, 15);
	SD.DC.SetDisasterPowerWeight(disPower::pwrHigh, 5);
	SD.DC.SetMinimumWait(2875);
	SD.DC.SetIgnoreChance(3);

	SD.DisasterSettings.Destroy();
	SD.DisasterSettings = CreateTimeTrigger(28000, "UpgradeDisasters4");
}

MISSION_API void UpgradeDisasters4()
{
	SD.DC.SetDisasterTypeWeight(disType::disQuake, 34);
	SD.DC.SetDisasterTypeWeight(disType::disStorm, 35);
	SD.DC.SetDisasterTypeWeight(disType::disMeteor, 15);
	SD.DC.SetDisasterTypeWeight(disType::disVortex, 15);
	SD.DC.SetDisasterTypeWeight(disType::disNone, 1);

	SD.DC.SetDisasterPowerWeight(disPower::pwrLow, 50);
	SD.DC.SetDisasterPowerWeight(disPower::pwrMedium, 30);
	SD.DC.SetDisasterPowerWeight(disPower::pwrHigh, 15);
	SD.DC.SetDisasterPowerWeight(disPower::pwrApocalyptic, 5);
	SD.DC.SetMinimumWait(2666);
	SD.DC.SetIgnoreChance(4);

	SD.DisasterSettings.Destroy();
}

// ---------------------------------------------
// Blight

struct BlightData
{
	int tick,
		speed;
} BD[] = { {0, 18},
		  {18000, 128},
		  {24000, 12},
		  {52000, 16},
		  {-1, -1} }; // Maybe make this scale with difficulty?

MISSION_API void CheckBlight()
{
	if (Game::Tick() >= BD[SD.BlightStep].tick && BD[SD.BlightStep].tick != -1)
	{
		Game::SetBlightSpeed(BD[SD.BlightStep].speed);
		++SD.BlightStep;
	}
}

// ---------------------------------------------
// Starship parts
#ifndef _COLONY
std::string GetPartName(MapID part)
{
	std::string names[] = { "EDWARD Satellite",
							"Solar Satellite",
							"Ion Drive Module",
							"Fusion Drive Module",
							"Command Module",
							"Fueling Systems",
							"Habitat Ring",
							"Sensor Package",
							"Skydock",
							"Stasis Systems",
							"Orbital Package",
							"Phoenix Module",
							"Rare Metals Cargo",
							"Common Metals Cargo",
							"Food Cargo",
							"Evacuation Module",
							"Children's Module" };
	return names[part - 0x58];
}

void ShareStarshipPart(MapID part, int sharingPlayer, bool share = true)
{
	std::string message = (std::string)Player[sharingPlayer].GetPlayerName() + " has deployed the " + GetPartName(part) + "!";
	SoundID sound;
	for (int i = 0; i < Game::NumHumans(); ++i)
	{
		if (i != sharingPlayer)
		{
			if (part == MapID::EDWARDSatellite)
			{
				sound = SoundID::Savant32;
			}
			else
			{
				sound = (SoundID)((int)SoundID::Savnt264 + (int)part - 0x5A);
			}
			Game::AddMessage(message, sound, i);
			if (share)
			{
				GiveStarshipPart(i, part);
			}
		}
	}
}

bool CheckStarshipPart(MapID part, bool share = true)
{
	for (int i = 0; i < Game::NumHumans(); ++i)
	{
		if (PlayerHasStarshipPart(i, part) > 0)
		{
			if (share)
			{
				ShareStarshipPart(part, i, share);
			}
			return true;
		}
	}
	return false;
}

MISSION_API void CheckEdwardSat()
{
	if (CheckStarshipPart(MapID::EDWARDSatellite))
	{
		SD.Edward.Destroy();
	}
}

MISSION_API void CheckSkydock()
{
	if (CheckStarshipPart(MapID::Skydock))
	{
		SD.Skydock[0].Enable();
		SD.Skydock[2].Destroy();
	}
}

MISSION_API void CheckIonDrive()
{
	if (CheckStarshipPart(MapID::IonDriveModule))
	{
		SD.IonDriv[0].Enable();
		SD.IonDriv[2].Destroy();
	}
}

MISSION_API void CheckFusionDrive()
{
	if (CheckStarshipPart(MapID::FusionDriveModule))
	{
		SD.FusDriv[0].Enable();
		SD.FusDriv[2].Destroy();
	}
}

MISSION_API void CheckFuelingSystems()
{
	if (CheckStarshipPart(MapID::FuelingSystems))
	{
		SD.FuelSys[0].Enable();
		SD.FuelSys[2].Destroy();
	}
}

MISSION_API void CheckCommandModule()
{
	if (CheckStarshipPart(MapID::CommandModule))
	{
		SD.CommMod[0].Enable();
		SD.CommMod[2].Destroy();
	}
}

MISSION_API void CheckHabitatRing()
{
	if (CheckStarshipPart(MapID::HabitatRing))
	{
		SD.HabRing[0].Enable();
		SD.HabRing[2].Destroy();
	}
}

MISSION_API void CheckSensorPackage()
{
	if (CheckStarshipPart(MapID::SensorPackage))
	{
		SD.SnsPack[0].Enable();
		SD.SnsPack[2].Destroy();
	}
}

MISSION_API void CheckStasisSystems()
{
	if (CheckStarshipPart(MapID::StasisSystems))
	{
		SD.StasSys[0].Enable();
		SD.StasSys[2].Destroy();
	}
}

MISSION_API void CheckOrbitalPackage()
{
	if (CheckStarshipPart(MapID::OrbitalPackage))
	{
		SD.OrbPack[0].Enable();
		SD.OrbPack[2].Destroy();
	}
}

MISSION_API void CheckPhoenixModule()
{
	if (CheckStarshipPart(MapID::PhoenixModule))
	{
		SD.PhnxMod[0].Enable();
		SD.PhnxMod[2].Destroy();
	}
}

MISSION_API void CheckCommonCargo()
{
	if (CheckStarshipPart(MapID::CommonMetalsCargo))
	{
		SD.ComCarg[0].Enable();
		SD.ComCarg[2].Destroy();
	}
}

MISSION_API void CheckRareCargo()
{
	if (CheckStarshipPart(MapID::RareMetalsCargo))
	{
		SD.RarCarg[0].Enable();
		SD.RarCarg[2].Destroy();
	}
}

MISSION_API void CheckFoodCargo()
{
	if (CheckStarshipPart(MapID::FoodCargo))
	{
		SD.FodCarg[0].Enable();
		SD.FodCarg[2].Destroy();
	}
}

MISSION_API void CheckEvacModule()
{
	// This trigger needs to stay active until all players have launched
	// Announce *each* player who launches the evac module
	// Set population to 0 when first launching the module
	// Track who has already launched and skip the logic
	for (int i = 0; i < Game::NumHumans(); ++i)
	{
		if (SD.hasEvaced[i])
		{
			continue;
		}
		else
		{
			if (PlayerHasStarshipPart(i, MapID::EvacuationModule) > 0)
			{
				ShareStarshipPart(MapID::EvacuationModule, i, false);
				Player[i].SetKids(0);
				Player[i].SetWorkers(0);
				Player[i].SetScientists(0);
				SD.hasEvaced[i] = true;

				// One-time trigger and patch management
				if (!SD.evacModuleRepatched)
				{
					EvacModulePatchAgain();
					SD.evacModuleRepatched = true;
					SD.Defeat[0].Disable();
					SD.Defeat[1].Disable();
					SD.EvacMod[0].Enable();
					//SD.EvacMod[2].Destroy();
				}
			}
		}
	}
}

MISSION_API void CheckEvacModule_Everyone()
{
	int numHumansDone = 0;
	for (int i = 0; i < Game::NumHumans(); i++)
	{
		bool livingCC = false;
		for (Unit u : PlayerBuildingEnum(i, MapID::CommandCenter))
		{
			if (u.IsLive())
			{
				livingCC = true;
				break;
			}
		}

		if (PlayerHasStarshipPart(i, MapID::EvacuationModule) || Player[i].GetPopulation() == 0 || Player[i].IsAI() || !livingCC)
		{
			numHumansDone++;
		}
	}
	if (numHumansDone == Game::NumHumans())
	{
		SD.EvacModEx[1].Enable();
		SD.EvacModEx[0].Destroy();
	}
}
#endif

// ---------------------------------------------
// NoResponseToTrigger
MISSION_API void None()
{
}
