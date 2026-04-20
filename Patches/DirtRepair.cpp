
#include <climits>

#include "Tethys/API/Unit.h"
#include "Tethys/API/Player.h"
#include "Tethys/API/Game.h"
#include "Tethys/API/Enumerators.h"
#include "Tethys/API/Trigger.h"
#include "Tethys/API/Mission.h"
#include "Tethys/Game/TubeConnection.h"

#include "Util.h"

#include <RequiredExports.h>

using namespace Tethys;
using namespace Tethys::TethysAPI;

// =====================================================================================================================
void DirtRepair(
  int  multiplier,
  int  divisor)
{
  static int callNumber = 0;

  const bool allowNegativeDamage = divisor < 0;
  if (allowNegativeDamage) {
    divisor = -divisor;
  }

  for (int i = 0; i < Game::NumPlayers(); ++i) {
    if (Player[i].IsHuman()) {
      for (Unit curUnit : PlayerBuildingEnum(i, MapID::None)) {
        auto*const pMo = curUnit.GetMapObject();

        if ((curUnit.IsLive()      == false)                  ||
            (curUnit.GetCommand()  == CommandType::Develop)   ||
            (curUnit.GetCommand()  == CommandType::UnDevelop) ||
            (pMo->pTubeConnection_ == nullptr))
        {
          continue;
        }

        int dmg = curUnit.GetDamage();
        if (dmg > 0) {
          const int dmgPrevented = pMo->pTubeConnection_->CalculateDIRTDamagePrevention();
          switch (dmgPrevented)
          {
          case 2500:            // heal HP every 1/4 mark
            break;

          case 1775:            // heal HP every 1/2 mark
            if ((callNumber % 2) != 0)
              continue;
            break;

          case 1250:            // heal HP every mark
            if (callNumber != 0)
              continue;
            break;

          case 625:
          case 0:
          default:
            continue;
          }

          //-- dmg; // Flat 1 damage reduction
          int repairAmount = (curUnit.GetMaxHitpoints() * multiplier) / divisor;
          dmg -= (multiplier >= 0) ? max(1, repairAmount) : min(-1, repairAmount);

          if (allowNegativeDamage) {
            if (dmg == INT_MIN) {
              dmg = INT_MIN + 1;
            }
          }
          else if (dmg < 0) {
            dmg = 0;
          }

          curUnit.SetDamage(dmg);
        }
      }
    }
  }

  callNumber = (callNumber + 1) % 4;
}

// =====================================================================================================================
void SetupDirtRepair() {
  CreateTimeTrigger(1 * 25, "DirtRepairProc", false);
}

// =====================================================================================================================
Export void DirtRepairProc() {
  return DirtRepair(3, 1000);
}
