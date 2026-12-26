// src: schema CBaseCombatWeapon (work/schemas/server.dll.json: m_flTimeWeaponIdle +0x7e8); class RTTI .?AVCBaseCombatWeapon@@
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags)
// Name: public Source SDK basecombatweapon_shared.h (vtable slot 284); the assignment of a networked float.
#include "../../include/source2/server_entities.h"

// server.dll:0x7c7760 (71 B)
void CBaseCombatWeapon::SetWeaponIdleTime(float flTime) {
    m_flTimeWeaponIdle = flTime;
}
