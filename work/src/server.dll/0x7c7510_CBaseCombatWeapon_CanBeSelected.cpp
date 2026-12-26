// src: RTTI (`??_7CBaseCombatWeapon@@6B@`); FUN_7c7510 (calls vtable +0x868 VisibleInWeaponSelection, tail-calls +0x870 HasAmmo)
// Area: game | recipe 14.29.30037 --profile valve /d2OptimizeMagicStatics-
// Slot 268, CBaseCombatWeapon::CanBeSelected in the public Source SDK.
#include "../../include/source2/server_entities.h"

// server.dll:0x7c7510 (46 B)
bool CBaseCombatWeapon::CanBeSelected() {
    if (!VisibleInWeaponSelection()) {
        return false;
    }
    return HasAmmo();
}
