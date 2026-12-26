// src: RTTI (.?AVC_EnvWind@@ in client.dll:0x8c0ae0)
// Reconstructed C_EnvWind methods: OnDataChanged.

#include "../../include/source2/client_env_wind.h"

static inline int32_t QueryEnvWindEntityIndex(C_EnvWind* pEnt) {
    int32_t nIdx;
    pEnt->QueryEntityIndex(&nIdx);
    return nIdx;
}

void C_EnvWind::OnDataChanged(int32_t nUpdateType) {
    int32_t nIdx = QueryEnvWindEntityIndex(this);
    m_EnvWindShared.Init(
        nIdx,
        m_EnvWindShared.m_iWindSeed,
        m_EnvWindShared.m_flStartTime,
        m_EnvWindShared.m_iInitialWindDir,
        m_EnvWindShared.m_flInitialWindSpeed);
    g_ClientThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(), &EnvWind_ClientThinkThunk, 0.0f);
    EnvWind_BaseOnDataChanged(this, nUpdateType);
}
