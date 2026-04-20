#include "AI.h"
#include "OP2DLL.h"

extern SaveData SD;
AiData* nb = &SD.AiBase;

MISSION_API void AiBase_BuiltRCC()
{
	// Record new tubes
	//nb->EW.RecordTube(GameMap::At(219, 5));	// Already in place to connect rare ore smelter
	nb->EW.RecordTube(GameMap::At(217, 7));
	nb->EW.RecordTube(GameMap::At(217, 8));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(232, 17), MapID::StandardLab);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(231, 16), GameMap::At(233, 18)), MapID::StandardLab, 1, MapID::Any, 0, "AiBase_BuiltSLab", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltSLab()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(229, 16));
	nb->EW.RecordTube(GameMap::At(230, 16));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(235, 9), MapID::CommonOreSmelter);
	//nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(234, 8), GameMap::At(236, 10)), MapID::CommonOreSmelter, 1, MapID::Any, 0, "AiBase_BuiltCS2", SD.AiBase.pId, true);
	nb->Expand[0] = CreateTimeTrigger(8, "AiBase_BuiltCS2", false);
}

MISSION_API void AiBase_BuiltCS2()
{
	// No need to build any new tubes, but we do need to initialize the mining group
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(235, 9));
	m = GameMap::GetUnitOnTile(GameMap::At(240, 8));
	if (s.id_ != 0 && s.GetType() == MapID::CommonOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::CommonOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.Common[1] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Common[1].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Common[1].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		nb->VF[0].RecordVehReinforceGroup(nb->Common[1], 5);

		int numTrucks = 0;
		for (ClosestEnumerator::Result r : ClosestEnumerator(s.GetLocation()))
		{
			Unit u = r.first;
			if (u.GetType() == MapID::CargoTruck && u.GetOwner() == nb->pId && u.GetAction() == ActionType::Done)
			{
				numTrucks++;
				nb->Common[1].TakeUnit(u);
				if (numTrucks >= 2)
				{
					break;
				}
			}
		}

		// Delete this trigger and reuse it for the next expansion item
		nb->Expand[0].Destroy();
		nb->SF.RecordBuilding(GameMap::At(218, 16), MapID::VehicleFactory);
		//nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(217, 15), GameMap::At(219, 17)), MapID::VehicleFactory, 1, MapID::Any, 0, "AiBase_BuiltVF2", SD.AiBase.pId, true);
		nb->Expand[0] = CreateTimeTrigger(8, "AiBase_BuiltVF2", false);
	}
}

MISSION_API void AiBase_BuiltVF2()
{
	Unit u = GameMap::GetUnitOnTile(GameMap::At(218, 16));
	if (u.id_ != 0 && u.GetType() == MapID::VehicleFactory && !u.IsUnderConstruction())
	{
		// Record new tubes
		nb->EW.RecordTube(GameMap::At(223, 16));
		nb->EW.RecordTube(GameMap::At(222, 16));
		nb->EW.RecordTube(GameMap::At(221, 16));

		// Create new VF group
		nb->VF[1] = CreateBuildingGroup(nb->pId);
		nb->VF[1].TakeUnit(u);
		nb->VF[1].RecordVehReinforceGroup(nb->Staging, 12);

		// Delete this trigger and reuse it for the next expansion item
		nb->Expand[0].Destroy();
		nb->SF.RecordBuilding(GameMap::At(218, 23), MapID::AdvancedLab);
		nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(217, 22), GameMap::At(219, 24)), MapID::AdvancedLab, 1, MapID::Any, 0, "AiBase_BuiltALab", SD.AiBase.pId, true);
	}
}

MISSION_API void AiBase_BuiltALab()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(218, 19));
	nb->EW.RecordTube(GameMap::At(218, 20));
	nb->EW.RecordTube(GameMap::At(218, 21));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(206, 5), MapID::RareOreSmelter);
	//nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(205, 4), GameMap::At(207, 6)), MapID::AdvancedLab, 1, MapID::Any, 0, "AiBase_RS2", SD.AiBase.pId, true);
	nb->Expand[0] = CreateTimeTrigger(8, "AiBase_BuiltRS2", false);
}

MISSION_API void AiBase_BuiltRS2()
{
	// No need to build any new tubes, but we do need to initialize the mining group
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(206, 5));
	m = GameMap::GetUnitOnTile(GameMap::At(210, 9));
	if (s.id_ != 0 && s.GetType() == MapID::RareOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::RareOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.Rare[1] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Rare[1].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Rare[1].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		nb->VF[0].RecordVehReinforceGroup(nb->Rare[1], 5);

		int numTrucks = 0;
		for (ClosestEnumerator::Result r : ClosestEnumerator(s.GetLocation()))
		{
			Unit u = r.first;
			if (u.GetType() == MapID::CargoTruck && u.GetOwner() == nb->pId && u.GetAction() == ActionType::Done)
			{
				numTrucks++;
				nb->Rare[1].TakeUnit(u);
				if (numTrucks >= 2)
				{
					break;
				}
			}
		}

		// Delete this trigger and reuse it for the next expansion item
		nb->Expand[0].Destroy();
		nb->SF.RecordBuilding(GameMap::At(211, 16), MapID::AdvancedResidence);
		nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(210, 15), GameMap::At(212, 17)), MapID::AdvancedResidence, 1, MapID::Any, 0, "AiBase_BuiltRes1", SD.AiBase.pId, true);
	}
}
MISSION_API void AiBase_BuiltRes1()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(215, 16));
	nb->EW.RecordTube(GameMap::At(214, 16));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(198, 6), MapID::Agridome);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(197, 5), GameMap::At(199, 7)), MapID::Agridome, 1, MapID::Any, 0, "AiBase_BuiltAgri2", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltAgri2()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(203, 6));
	nb->EW.RecordTube(GameMap::At(202, 6));
	nb->EW.RecordTube(GameMap::At(201, 6));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(236, 17), MapID::MedicalCenter);	// No ned to make new tubes for this one
	nb->SF.RecordBuilding(GameMap::At(211, 12), MapID::MedicalCenter);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(210, 11), GameMap::At(213, 13)), MapID::MedicalCenter, 1, MapID::Any, 0, "AiBase_BuiltMedCenter", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltMedCenter()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(211, 14));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(198, 11), MapID::AdvancedResidence);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(197, 10), GameMap::At(199, 12)), MapID::AdvancedResidence, 1, MapID::Any, 0, "AiBase_BuiltRes2", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltRes2()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(198, 8));
	nb->EW.RecordTube(GameMap::At(198, 9));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(198, 17), MapID::Agridome);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(197, 16), GameMap::At(199, 18)), MapID::Agridome, 1, MapID::Any, 0, "AiBase_BuiltAgri3", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltAgri3()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(198, 14));
	nb->EW.RecordTube(GameMap::At(198, 15));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(205, 17), MapID::DIRT);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(204, 16), GameMap::At(206, 18)), MapID::DIRT, 1, MapID::Any, 0, "AiBase_BuiltDirt1", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltDirt1()
{
	// Record new tubes
	for (int x = 201; x < 210; x++)
	{
		nb->EW.RecordTube(GameMap::At(x, 17));
	}

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(211, 22), MapID::GORF);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(210, 21), GameMap::At(212, 23)), MapID::GORF, 1, MapID::Any, 0, "AiBase_BuiltGorf", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltGorf()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(211, 19));
	nb->EW.RecordTube(GameMap::At(211, 20));

	// Delete this trigger and reuse it for the next expansion item
	nb->Expand[0].Destroy();
	nb->SF.RecordBuilding(GameMap::At(226, 23), MapID::DIRT);
	nb->Expand[0] = CreateEscapeTrigger(MapRect(GameMap::At(225, 22), GameMap::At(227, 24)), MapID::DIRT, 1, MapID::Any, 0, "AiBase_BuiltDirt2", SD.AiBase.pId, true);
}

MISSION_API void AiBase_BuiltDirt2()
{
	// Record new tubes
	nb->EW.RecordTube(GameMap::At(226, 19));
	nb->EW.RecordTube(GameMap::At(226, 20));
	nb->EW.RecordTube(GameMap::At(226, 21));

	nb->Expand[0].Destroy();
	nb->Expand[0] = CreateTimeTrigger(8, "AiBase_BuiltObservatory", false);

	// Record additional smelters and a third VF if difficulty is > 5
	if (SD.difficultyLevel > 5)
	{
		nb->SF.RecordBuilding(GameMap::At(240, 5), MapID::CommonOreSmelter);
		nb->SF.RecordBuilding(GameMap::At(206, 9), MapID::RareOreSmelter);
		nb->SF.RecordBuilding(GameMap::At(205, 22), MapID::VehicleFactory);
		nb->Expand[1] = CreateTimeTrigger(8, "AiBase_BuiltCS3", false);
		nb->Expand[2] = CreateTimeTrigger(8, "AiBase_BuiltRS3", false);
		nb->Expand[3] = CreateTimeTrigger(8, "AiBase_BuiltVF3", false);
	}

	// Record an observatory and some meteor defenses
	nb->SF.RecordBuilding(GameMap::At(240, 11), MapID::Observatory);
	nb->SF.RecordBuilding(GameMap::At(235, 14), MapID::MeteorDefense);
	nb->SF.RecordBuilding(GameMap::At(206, 13), MapID::MeteorDefense);

	// Record guard posts based on difficulty level
	if (SD.difficultyLevel < 5)
	{
		nb->SF.RecordBuilding(GameMap::At(184, 32), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 30), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 28), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 26), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 24), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 22), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 20), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 18), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 16), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 14), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 12), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 10), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 8), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 6), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 4), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 2), MapID::GuardPost, MapID::ThorsHammer);
	}
	else if (SD.difficultyLevel < 10)
	{
		nb->SF.RecordBuilding(GameMap::At(184, 32), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 30), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 28), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 26), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 24), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 22), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 20), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 18), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 16), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 14), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 12), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 10), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 8), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 6), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 4), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 2), MapID::GuardPost, MapID::ThorsHammer);

		nb->SF.RecordBuilding(GameMap::At(188, 32), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 30), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(188, 28), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(188, 26), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(188, 24), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 22), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 20), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(188, 18), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(188, 16), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 14), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(188, 12), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(188, 10), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 8), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(188, 6), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 4), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(188, 2), MapID::GuardPost, MapID::ThorsHammer);
	}
	else
	{
		nb->EW.SetTargCount(MapID::Earthworker, MapID::None, 3);
		for (int y = 2; y < 33; y++)
		{
			nb->EW.RecordTube(GameMap::At(186, y));
		}
		for (int y = 2; y < 33; y++)
		{
			nb->EW.RecordTube(GameMap::At(190, y));
		}
		for (int x = 185; x < 197; x++)
		{
			nb->EW.RecordTube(GameMap::At(x, 11));
		}
		nb->SF.RecordBuilding(GameMap::At(184, 32), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 30), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 28), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 26), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 24), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 22), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 20), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 18), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 16), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 14), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 12), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 10), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 8), MapID::GuardPost, MapID::EMP);
		nb->SF.RecordBuilding(GameMap::At(184, 6), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(184, 4), MapID::GuardPost, MapID::AcidCloud);
		nb->SF.RecordBuilding(GameMap::At(184, 2), MapID::GuardPost, MapID::ThorsHammer);

		nb->SF.RecordBuilding(GameMap::At(188, 32), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 30), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 28), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 26), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 24), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 22), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 20), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 18), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 16), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 14), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 12), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 10), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 8), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 6), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 4), MapID::GuardPost, MapID::ThorsHammer);
		nb->SF.RecordBuilding(GameMap::At(188, 2), MapID::GuardPost, MapID::ThorsHammer);
	}

	nb->SF.RecordBuilding(GameMap::At(234, 32), MapID::GuardPost, MapID::ThorsHammer);
	nb->SF.RecordBuilding(GameMap::At(236, 34), MapID::GuardPost, MapID::AcidCloud);
	nb->SF.RecordBuilding(GameMap::At(238, 36), MapID::GuardPost, MapID::EMP);
	nb->SF.RecordBuilding(GameMap::At(240, 38), MapID::GuardPost, MapID::AcidCloud);
	nb->SF.RecordBuilding(GameMap::At(242, 40), MapID::GuardPost, MapID::ThorsHammer);
	nb->SF.RecordBuilding(GameMap::At(244, 42), MapID::GuardPost, MapID::ThorsHammer);
	nb->SF.RecordBuilding(GameMap::At(246, 44), MapID::GuardPost, MapID::EMP);
	nb->SF.RecordBuilding(GameMap::At(248, 46), MapID::GuardPost, MapID::AcidCloud);
	nb->SF.RecordBuilding(GameMap::At(250, 46), MapID::GuardPost, MapID::EMP);
	nb->SF.RecordBuilding(GameMap::At(252, 46), MapID::GuardPost, MapID::ThorsHammer);
	

}

MISSION_API void AiBase_BuiltCS3()
{
	// No need to build any new tubes, but we do need to initialize the mining group
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(240, 5));
	m = GameMap::GetUnitOnTile(GameMap::At(240, 8));
	if (s.id_ != 0 && s.GetType() == MapID::CommonOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::CommonOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.Common[2] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Common[2].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Common[2].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		nb->VF[1].RecordVehReinforceGroup(nb->Common[2], 5);

		// Delete this trigger
		nb->Expand[1].Destroy();
	}
}

MISSION_API void AiBase_BuiltRS3()
{
	Unit s, m;
	s = GameMap::GetUnitOnTile(GameMap::At(206, 9));
	m = GameMap::GetUnitOnTile(GameMap::At(210, 9));
	if (s.id_ != 0 && s.GetType() == MapID::RareOreSmelter && !s.IsUnderConstruction() &&
		m.id_ != 0 && m.GetType() == MapID::RareOreMine && !m.IsUnderConstruction())
	{
		SD.AiBase.Rare[2] = CreateMiningGroup(SD.AiBase.pId);
		SD.AiBase.Rare[2].Setup(m, s, GetMiningGroupRect(m.GetLocation(), s.GetLocation()));
		SD.AiBase.Rare[2].SetTargCount(MapID::CargoTruck, MapID::None, 2);
		nb->VF[1].RecordVehReinforceGroup(nb->Rare[2], 5);

		nb->EW.RecordTube(GameMap::At(206, 12));
		nb->EW.RecordTube(GameMap::At(206, 13));
		nb->EW.RecordTube(GameMap::At(206, 14));
		nb->EW.RecordTube(GameMap::At(206, 15));

		// Delete this trigger
		nb->Expand[2].Destroy();
	}
}

MISSION_API void AiBase_BuiltVF3()
{
	Unit u = GameMap::GetUnitOnTile(GameMap::At(205, 22));
	if (u.id_ != 0 && u.GetType() == MapID::VehicleFactory && !u.IsUnderConstruction())
	{
		// Record new tubes
		for (int y = 18; y < 21; ++y)
		{
			nb->EW.RecordTube(GameMap::At(205, y));
		}
		for (int x = 206; x < 210; ++x)
		{
			nb->EW.RecordTube(GameMap::At(x, 22));
		}

		// Create new VF group
		nb->VF[2] = CreateBuildingGroup(nb->pId);
		nb->VF[2].TakeUnit(u);
		nb->VF[2].RecordVehReinforceGroup(nb->Defense, 15);
		nb->VF[2].RecordVehReinforceGroup(nb->Staging, 15);

		// Delete this trigger
		nb->Expand[3].Destroy();
	}
}

MISSION_API void AiBase_BuiltObservatory()
{
	nb->SF.RecordBuilding(GameMap::At(240, 11), MapID::Observatory);
	nb->SF.RecordBuilding(GameMap::At(235, 14), MapID::MeteorDefense);
	nb->SF.RecordBuilding(GameMap::At(206, 13), MapID::MeteorDefense);

	// Tubes for Observatory
	nb->EW.RecordTube(GameMap::At(237, 10));
	nb->EW.RecordTube(GameMap::At(238, 10));

	// Tubes for MD1
	for (int y = 11; y < 16; ++y)
	{
		nb->EW.RecordTube(GameMap::At(235, y));
	}

	// Tubes for MD2
	for (int y = 7; y < 16; ++y)
	{
		nb->EW.RecordTube(GameMap::At(206, y));
	}
}

// ----------------------------------------------------------------------------

MISSION_API void AiRepairCheck()
{
	// Manage repair list
	int numSlotsAvailable = 0;
	for (int i = 0; i < MAX_REPAIR; ++i)
	{
		RepairData* cur = &(nb->RepairList[i]);

		// Empty slot
		if (cur->unitToRepair.id_ == 0)
		{
			numSlotsAvailable++;
		}
		else
		{
			// If damaged structure is fully repaired, or either unit is dead, clear this entry from the list
			if (cur->unitToRepair.GetDamage() < 1 || !cur->repairingUnit.IsLive() || !cur->unitToRepair.IsLive())
			{
				cur->repairingUnit.id_ = 0;
				cur->unitToRepair.id_ = 0;
				numSlotsAvailable++;
			}
		}
	}

	// Start looking for damaged structures
	InRectEnumerator baseArea(MapRect(GameMap::At(176, 1), GameMap::At(256, 26)));
	for (auto spider : nb->Repair)
	{
		if (numSlotsAvailable > 0 && spider.GetAction() == ActionType::Done)
		{
			for (auto toRepair : baseArea)
			{
				if (toRepair.GetOwner() == nb->pId && toRepair.IsBuilding() && !toRepair.IsUnderConstruction())
				{
					if ((toRepair.GetType() == MapID::Tokamak && toRepair.GetDamage() > 90) || (toRepair.GetType() != MapID::Tokamak && toRepair.GetDamage() > 0))
					{
						// Make sure this building isn't already being repaired
						bool alreadyOnList = false;
						int nextIndex = -1;
						for (int i = 0; i < MAX_REPAIR; ++i)
						{
							if (nb->RepairList[i].unitToRepair == toRepair)
							{
								alreadyOnList = true;
								break;
							}
							else if (nextIndex == -1 && nb->RepairList[i].unitToRepair.id_ == 0)
							{
								nextIndex = i;
							}
						}
						if (!alreadyOnList)
						{
							Repair(spider.id_, toRepair.id_);
							nb->RepairList[nextIndex].repairingUnit = spider;
							nb->RepairList[nextIndex].unitToRepair = toRepair;
							numSlotsAvailable--;
							break;
						}
					}
				}
			}
		}
	}
}

MISSION_API void AiStatusCheck()
{
	// Attack checks
	if (Game::Tick() >= nb->nextAttackTick)
	{
		nb->Attacking.TakeAllUnits(&nb->Staging);
		nb->Staging.TakeAllUnits(&nb->Defense);
		nb->attackNum = nb->attackNum > 20 ? 20 : nb->attackNum + 1;	// Almost certainly not necessary, but cap at 20 to prevent overflow.
		UpdateFightGroups();
	}
}
