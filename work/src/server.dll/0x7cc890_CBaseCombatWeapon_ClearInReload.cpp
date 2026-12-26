// src: schema (CBaseCombatWeapon::m_bInReload +0x821); FUN_7cc890
// Area: game | recipe 14.29.30037 --profile valve /d2OptimizeMagicStatics-
// Name: public Source SDK basecombatweapon_shared.h (vtable slot 308); the assignment of a networked member.
#include "../../include/source2/server_entities.h"

// server.dll:0x7cc890 (57 B)
void CBaseCombatWeapon::AbortReload() {
    m_bInReload = false;
}
