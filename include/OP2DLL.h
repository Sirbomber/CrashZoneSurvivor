#pragma once

int CreateStarshipPartTrigger(int _part, const char* _callback);

void MoveUnit(int _uId, int _x, int _y);
void DoBuildStructure(int _cvId, int _atX, int _atY);
bool ToggleHFL(bool _init);
void Repair(int _repairingUnitId, int _unitToRepairId);
void DoOreHauling(int _mineId, int _smelterId, int _truckId);
void TransferStructureKit(int _sfId, int _bay);
void DumpTruckCargo(int _uId);
void LoadOrUnloadCargo(int _uId, bool _load);
void GiveStarshipPart(int _pId, int _part);
int PlayerHasStarshipPart(int _pId, int _part);
