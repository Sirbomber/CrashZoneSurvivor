#include <Tethys\API\Game.h>
#include <Tethys\API\Player.h>
#include <Tethys\API\Trigger.h>
#include <Tethys\API\Unit.h>
#include "PlayerEvents.h"
#include "MissionSetup.h"

using namespace Tethys;
using namespace Tethys::TethysAPI; 

extern SaveData SD;

Trigger CreateMicrobeWallUpgradeCheck()
{
	return CreateResearchTrigger(8403, "ShareMicrobeWallTech", -1, true);
}

Trigger CreateLavaWallUpgradeCheck()
{
	return CreateResearchTrigger(5702, "ShareLavaWallTech", -1, true);
}

MISSION_API void ShareMicrobeWallTech()
{
	for (int i = 0; i < Game::NumHumans(); ++i)
	{
		// For everyone else, send a message indicating they're getting the tech and mark it off
		if (!Player[i].HasTechnology(8403))
		{
			Game::AddMessage("Receiving Microbe Wall upgrade...", SoundID::Lab_3, i);
			Player[i].MarkResearchComplete(8403);
		}
		// For the player who researched it, notify them they're being forced to share the tech
		else
		{
			Game::AddMessage("Transmitting Microbe Wall upgrade...", SoundID::Lab_3, i);
		}
	}

	SD.Pe_ShareMicrobeWallUpgrade.Destroy();
}

MISSION_API void ShareLavaWallTech()
{
	for (int i = 0; i < Game::NumHumans(); ++i)
	{
		// For everyone else, send a message indicating they're getting the tech and mark it off
		if (!Player[i].HasTechnology(5702))
		{
			Game::AddMessage("Receiving Lava Wall upgrade...", SoundID::Lab_3, i);
			Player[i].MarkResearchComplete(5702);
		}
		// For the player who researched it, notify them they're being forced to share the tech
		else
		{
			Game::AddMessage("Transmitting Lava Wall upgrade...", SoundID::Lab_3, i);
		}
	}

	SD.Pe_ShareLavaWallUpgrade.Destroy();
}