// src: RTTI CPostProcessController (vtable slot 7 override); schema CPostProcessController::m_bMaster (+0x464)
// guess: spawn flag 1 marks the master controller.
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// The state flag is a CNetworkVar (work/src/server.dll/include/networkvar.h); assigning it gives the shipped
// NetworkStateChanged argument order.
#include "include/env_networked_toggles.h"

// server.dll:0x915510 (85 B)
void CPostProcessController::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_bMaster = (m_spawnflags & 1) != 0;
}
