#pragma once

#include <Tethys\API\Unit.h>
#include <Tethys\API\Trigger.h>

#ifdef NotNeededForThisMission
// Food in trucks
Tethys::TethysAPI::Trigger CreateFoodInTrucksCheck();
void ProcessNewAgridome(Tethys::TethysAPI::Unit _u);		/* Call this from OnCreateUnit when a new agridome is built (or otherwise created)
                                                               Theoretically we can also call this after loading a save game to populate the agridome list */
void GetFoodFromTrucks(int _pId, bool _onlyOne = false);	/* Call this when transferring food from a cargo truck into the player's global food storage.
                                                               Set _onlyOne if you only want to unload one truck (regular eating), leave it unset to transfer
                                                               all cargo trucks (when a new agridome is built) */

// Evacuation transports
Tethys::TethysAPI::Trigger CreateNoStructuresCheck();
void NoStructures(int _pId);                                /* Call this when a player has no remaining structures to kill colonists
                                                               there isn't room in Evac Transports for */
#endif

// Wall HP tech sharing
Tethys::TethysAPI::Trigger CreateMicrobeWallUpgradeCheck(); /* Setup wall HP upgrade check for sharing */
Tethys::TethysAPI::Trigger CreateLavaWallUpgradeCheck();
