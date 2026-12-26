// src: RTTI CEnvSky (vtable slot 7 override); schema CEnvSky::m_bEnabled (+0x65c), m_bStartDisabled (+0x640)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// The state flag is a CNetworkVar (work/src/server.dll/include/networkvar.h); assigning it gives the shipped
// NetworkStateChanged argument order.
#include "include/env_networked_toggles.h"

// server.dll:0x3b8730 (85 B)
void CEnvSky::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_bEnabled = !m_bStartDisabled;
}
