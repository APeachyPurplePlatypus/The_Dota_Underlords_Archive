#pragma once
// Methods of CBaseCombatWeapon that server_entities.h does not declare in the class.
// src: public Source SDK game/shared/basecombatweapon_shared.cpp.
#include "server_entities.h"

class CBaseCombatWeaponOps : public CBaseCombatWeapon {
public:
    void SendViewModelAnim(int nSequence); // server.dll:0x7c8fc0 (298 B, slot 281 of .?AVCBaseCombatWeapon@@)
};
static_assert(sizeof(CBaseCombatWeaponOps) == sizeof(CBaseCombatWeapon), "CBaseCombatWeaponOps adds no fields");
