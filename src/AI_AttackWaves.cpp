#include "AI.h"
#include "OP2DLL.h"

extern SaveData SD;

void Diff1()
{
	// Small, infrequent attacks starting at tick 35030.  Plenty of time for a beginner to build up their own forces.
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.nextAttackTick = 40030;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.nextAttackTick = 49030;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.nextAttackTick = 56030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 64290;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);	// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	// Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 74290;
		break;
	case 6:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 82290;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.nextAttackTick = 93290;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.nextAttackTick += (7000 + Game::GetRand(5000));
		break;
	}
}

void Diff2()
{
	// Attacks are a little bit stronger than playing solo on easy.
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.nextAttackTick = 40030;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 8);
		SD.AiBase.nextAttackTick = 48520;
		break;
	case 3:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 57090;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 63170;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 71290;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);	// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	// Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.nextAttackTick = 81290;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.nextAttackTick = 93290;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.nextAttackTick = 101290;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.nextAttackTick += (6500 + Game::GetRand(5000));
		break;
	}
}

void Diff3()
{
	// Attacks are stronger still and more frequent, and also start at tick 32730 (about 23 marks earlier).
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 8);
		SD.AiBase.nextAttackTick = 39580;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 10);
		SD.AiBase.nextAttackTick = 47520;
		break;
	case 3:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.nextAttackTick = 56030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 62010;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 70330;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);	// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	// Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 80410;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 91900;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 100010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick += (6200 + Game::GetRand(4900));
		break;
	}
}

void Diff4()
{
	// Yet stronger attack waves.
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 9);
		SD.AiBase.nextAttackTick = 39180;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.nextAttackTick = 46920;
		break;
	case 3:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 55030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 62010;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 68330;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);	// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	// Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 77410;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 89400;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 98010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick += (6200 + Game::GetRand(4600));
		break;
	}
}

void Diff5()
{
	// Mostly the same attack waves as Diff4 but AI gets upgrades faster, and there's also an extra wave between that very long gap in the late game.
	switch (SD.AiBase.attackNum)
	{
	case 1:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 9);
		SD.AiBase.nextAttackTick = 38660;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.nextAttackTick = 46920;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(10303);	// Advanced Armoring Systems
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 55030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 62010;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 68330;
		break;
	case 6:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 76410;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 82770;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.nextAttackTick = 89400;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);	// Tiger Speed Modification
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 98010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick += (6200 + Game::GetRand(4500));
		break;
	}
}

void Diff6()
{
	// Same waves as Diff5 but they hit much sooner
	switch (SD.AiBase.attackNum)
	{
	case 1:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 9);
		SD.AiBase.nextAttackTick = 35660;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 11);
		SD.AiBase.nextAttackTick = 42920;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(10303);	// Advanced Armoring Systems
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 49030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 55010;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 61330;
		break;
	case 6:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 69410;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 74770;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.nextAttackTick = 80150;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);	// Tiger Speed Modification
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 86010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick += (4200 + Game::GetRand(3900));
		break;
	}
}

void Diff7()
{
	// Smaller but more frequent attack waves starting at tick 27030
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 9);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 7);
		SD.AiBase.nextAttackTick = 30111;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 9);
		SD.AiBase.nextAttackTick = 33525;
		break;
	case 3:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 1);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 3);
		SD.AiBase.nextAttackTick = 37030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 1);
		SD.AiBase.nextAttackTick = 38150;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 42420;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 47122;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 51080;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		Player[SD.AiBase.pId].MarkResearchComplete(10303);	// Advanced Armoring Systems
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 55555;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 61089;
		break;
	case 10:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 66666;
		break;
	case 11:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 1);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 72030;
		break;
	case 12:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 1);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 1);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 77730;
		break;
	case 13:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);		// Tiger Speed Modification
		Player[SD.AiBase.pId].MarkResearchComplete(9704);		// Laser Intensity Upgrade
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 1);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 82010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick += (3200 + Game::GetRand(1100));
		break;
	}
}

void Diff8()
{
	// Main defense group spawns with 14 lynx on this difficulty until Diff10.
	// Compared to Diff7, attack waves are just as frequent but have more units in them.
	// Upgrades also come earlier.
	switch (SD.AiBase.attackNum)
	{
	case 1:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 14);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 10);
		SD.AiBase.nextAttackTick = 30111;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 14);
		SD.AiBase.nextAttackTick = 33525;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.nextAttackTick = 37030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 38150;
		break;
	case 5:
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 42420;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		Player[SD.AiBase.pId].MarkResearchComplete(10303);		// Advanced Armoring Systems
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 47122;
		break;
	case 7:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 51080;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 55555;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 61089;
		break;
	case 10:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 66666;
		break;
	case 11:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 72030;
		break;
	case 12:
		Player[SD.AiBase.pId].MarkResearchComplete(9704);		// Laser Intensity Upgrade
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 77730;
		break;
	case 13:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);		// Tiger Speed Modification
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 82010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.nextAttackTick += (3200 + Game::GetRand(1100));
		break;
	}
}

void Diff9()
{
	// Mostly unchanged sicne Diff8 but the AI techs up faster
	switch (SD.AiBase.attackNum)
	{
	case 1:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 14);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 10);
		SD.AiBase.nextAttackTick = 30111;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 14);
		SD.AiBase.nextAttackTick = 33525;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 6);
		SD.AiBase.nextAttackTick = 37030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.nextAttackTick = 38150;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 42420;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		Player[SD.AiBase.pId].MarkResearchComplete(10303);		// Advanced Armoring Systems
		Player[SD.AiBase.pId].MarkResearchComplete(9704);		// Laser Intensity Upgrade
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 6);
		SD.AiBase.nextAttackTick = 47122;
		break;
	case 7:
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 51080;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 55555;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 61089;
		break;
	case 10:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 66666;
		break;
	case 11:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 72030;
		break;
	case 12:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 77730;
		break;
	case 13:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);		// Tiger Speed Modification
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 82010;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.nextAttackTick += (3200 + Game::GetRand(1100));
		break;
	}
}

void Diff10()
{
	// Attacks start at tick 23811 (32 marks faster) starting at Diff10
	switch (SD.AiBase.attackNum)
	{
	case 1:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsin
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 16);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 12);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.nextAttackTick = 27214;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(5603);	// Heat Dissipation Systems (E)
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 16);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.nextAttackTick = 31555;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Scout-Class Drive Train Refit
		Player[SD.AiBase.pId].MarkResearchComplete(7403);	// Increased Capacitance Circuitry
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 2);
		SD.AiBase.nextAttackTick = 36360;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 41000;
		break;
	case 5:
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 20);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 46666;
		break;
	case 6:
		Player[SD.AiBase.pId].MarkResearchComplete(10303);		// Advanced Armoring Systems
		Player[SD.AiBase.pId].MarkResearchComplete(9704);		// Laser Intensity Upgrade
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 1);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 20);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 10);
		SD.AiBase.nextAttackTick = 52079;
		break;
	case 7:
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher (E)
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 1);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 3);
		SD.AiBase.nextAttackTick = 58200;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	    // Panther Drive Train Refit
		Player[SD.AiBase.pId].MarkResearchComplete(8309);		// Reinforced Panther Construction
		break;
	case 9:
		break;
	case 10:
		break;
	case 11:
		break;
	case 12:
		break;
	case 13:
		break;
	case 14:
		break;
	default:
		break;
	}
}

void Diff11()
{
	// AI starts with Panthers instead of Lynx at this difficulty and above.  Initial spawn counts reduced to compensate.
	// 4 panthers on defense, 6 on offense
}

void Diff12()
{
	//
}

void Diff13()
{
	//
}

void Diff14()
{
	// AI spawns with 14 panthers in defense group at this difficulty and above
}

void Diff15()
{
	// AI finally gets DTPs at the highest possible difficulty level
}

void UpdateFightGroups()
{
	SD.AiBase.Defense.ClearTargCount();
	SD.AiBase.Staging.ClearTargCount();

	// Note: descriptions above each case are *examples* of what could cause that difficulty, not a definitive list.
	// Use them as a guideline when thinking about what's appropriate to throw at the player(s) and when.
	switch (SD.difficultyLevel)
	{
	// Solo play, easy
	case 1:
		Diff1();
		break;
	// Solo play, normal or two players on easy
	case 2:
		Diff2();
		break;
	// Solo play, hard or three players on easy
	case 3:
		Diff3();
		break;
	// Two players on normal
	case 4:
		Diff4();
		break;
	// Five players on easy
	case 5:
		Diff5();
		break;
	// Two players on hard
	case 6:
		Diff6();
		break;
	// Three players on normal + one on easy
	case 7:
		Diff7();
		break;
	// Two players on hard + one on normal
	case 8:
		Diff8();
		break;
	// Three players on normal + one on hard
	case 9:
	default:	// Test until I finish writing attack waves for higher difficulties
		Diff9();
		break;
		/*
	// Five players on normal
	case 10:
		Diff10();
		break;
	// Four players on normal + one on hard
	case 11:
		Diff11();
		break;
	// Three players on hard + one on normal + one on easy
	case 12:
		Diff12();
		break;
	// Four players on hard + one on normal
	case 13:
		Diff13();
		break;
	// Four players on hard + one on normal
	case 14:
		Diff14();
		break;
	// Five players on hard
	case 15:
		Diff15();
		break;
	default:
		Diff5();
		break;
		*/
	}
}

/*
	switch (SD.AiBase.attackNum)
	{
	case 1:
		// Reference
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, 4 * ((SD.difficultyLevel / 3) + 1));		// Min: 5; Max: 24
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 3 * ((SD.difficultyLevel / 5) + 1));		// Min: 3; Max: 12
		SD.AiBase.nextAttackTick = 38030;
		break;
	case 2:
		Player[SD.AiBase.pId].MarkResearchComplete(5111);	// Independent Turret Power System
		Player[SD.AiBase.pId].MarkResearchComplete(7206);	// Advanced Combat Chassis
		Player[SD.AiBase.pId].MarkResearchComplete(5506);	// Directional Magnetic Fields
		Player[SD.AiBase.pId].MarkResearchComplete(5508);	// Electromagnetic Pulsing
		Player[SD.AiBase.pId].MarkResearchComplete(8306);	// Enhanced Defensive Fortifications
		
		int numToSpawn = ((SD.difficultyLevel / 3) + 1) * 6;
		numToSpawn /= 3;
		numToSpawn > 9 ? 9 : numToSpawn;
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::Laser, numToSpawn);								// Min: 2; Max : 9
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::RailGun, numToSpawn);								// Min: 2; Max : 9
		SD.AiBase.Defense.SetTargCount(MapID::Lynx, MapID::EMP, numToSpawn);									// 
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 4 * ((SD.difficultyLevel / 3) + 1));		// Min: 5; Max: 24
		SD.AiBase.nextAttackTick = 49030;
		break;
	case 3:
		Player[SD.AiBase.pId].MarkResearchComplete(7206);		// Scout-class Drive Train Refit
		Player[SD.AiBase.pId].MarkResearchComplete(10303);	// Advanced Armoring Systems
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 9);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::Laser, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::RailGun, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Lynx, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 56030;
		break;
	case 4:
		Player[SD.AiBase.pId].MarkResearchComplete(7403);		// Increased Capacitance Circuitry
		Player[SD.AiBase.pId].MarkResearchComplete(8503);		// Acid Weaponry
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::RailGun, 9);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 9);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 4);
		SD.AiBase.nextAttackTick = 63290;
		break;
	case 5:
		Player[SD.AiBase.pId].MarkResearchComplete(8309);	// Reinforced Panther Construction
		Player[SD.AiBase.pId].MarkResearchComplete(8407);	// Panther Drive Train Refit
		Player[SD.AiBase.pId].MarkResearchComplete(9707);	// Coaxial Plasma Accelerators
		Player[SD.AiBase.pId].MarkResearchComplete(7211);	// Extended-Range Projectile Launcher
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::ThorsHammer, 7);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::Laser, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::RailGun, 9);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 7);
		SD.AiBase.nextAttackTick = 72290;
		break;
	case 6:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::ThorsHammer, 7);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Panther, MapID::AcidCloud, 4);
		SD.AiBase.nextAttackTick = 81290;
		break;
	case 7:
		Player[SD.AiBase.pId].MarkResearchComplete(10305);	// Grenade Loading Mechanism (E)
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 3);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::RailGun, 5);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 2);
		SD.AiBase.nextAttackTick = 88290;
		break;
	case 8:
		Player[SD.AiBase.pId].MarkResearchComplete(11999);	// Tiger Speed Upgrade
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 8);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 6);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 6);
		SD.AiBase.nextAttackTick = 96777;
		break;
	case 9:
		Player[SD.AiBase.pId].MarkResearchComplete(12101);	// Supercapacitor Fabrication
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 4);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 8);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 8);
		SD.AiBase.nextAttackTick = 12666;
		break;
	default:
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 10);
		SD.AiBase.Defense.SetTargCount(MapID::Tiger, MapID::AcidCloud, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::Laser, 2);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::EMP, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::ThorsHammer, 10);
		SD.AiBase.Staging.SetTargCount(MapID::Tiger, MapID::AcidCloud, 10);
		SD.AiBase.nextAttackTick += (4000 + Game::GetRand(4000));
		break;
	}
}
*/
