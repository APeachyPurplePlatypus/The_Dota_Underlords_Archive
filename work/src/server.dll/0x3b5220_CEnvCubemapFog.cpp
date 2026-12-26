// src: RTTI CEnvCubemapFog; schema CEnvCubemapFog::m_bActive (+0x45c), m_bStartDisabled (+0x45d);
//      str "InputEnable", "InputDisable" (datadesc @0x3b4b40)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// The state flag is a CNetworkVar (work/src/server.dll/include/networkvar.h); assigning it gives the shipped
// NetworkStateChanged argument order. The effect toggles write the EF_NODRAW (0x20) change and the transmit-state
// update the same way the recorded CSprite/CBaseViewModel sources do; the depth counter is the shared global at
// 0x1298bdc, declared file-local as in those sources (its address never escapes).
#include "include/env_networked_toggles.h"

static int32_t s_nUpdateTransmitStateDepth; // src: server.dll:0x1298bdc

// server.dll:0x3b5220 (85 B)
void CEnvCubemapFog::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_bActive = !m_bStartDisabled;
}

// server.dll:0x3b5280 (118 B)
void CEnvCubemapFog::InputDisable(inputdata_t& inputdata) {
    SetEffects(static_cast<int>(m_fEffects | 0x20u));
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
    }
    m_bActive = false;
}

// server.dll:0x3b5300 (125 B)
void CEnvCubemapFog::InputEnable(inputdata_t& inputdata) {
    SetEffects(static_cast<int>(m_fEffects & ~0x20u));
    m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
    }
    m_bActive = true;
}
