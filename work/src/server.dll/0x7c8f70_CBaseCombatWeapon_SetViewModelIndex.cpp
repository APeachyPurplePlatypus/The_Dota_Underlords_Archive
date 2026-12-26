// src: schema (CBaseCombatWeapon::m_nViewModelIndex +0x7ac); FUN_7c8f70
// Area: game | recipe 14.29.30037 --profile valve /d2OptimizeMagicStatics-
// Name: public Source SDK basecombatweapon_shared.h (vtable slot 279); the assignment of a networked member.
#include "../../include/source2/server_entities.h"

// server.dll:0x7c8f70 (66 B)
void CBaseCombatWeapon::SetViewModelIndex(int32_t nIndex) {
    m_nViewModelIndex = nIndex;
}
