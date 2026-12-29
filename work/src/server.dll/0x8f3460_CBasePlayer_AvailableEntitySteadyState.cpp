// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x8f3460, slot 564, 328 B across 6 chained chunks);
//      str ("rate", "ent_steadystate_interval", "ent_steadystate_batchsize");
//      schema (CBasePlayer::m_lastEntitySteadyState +0x14d4, m_availableEntitySteadyState +0x14d8,
//              CBaseEntity::m_iTeamNum +0x23f).
#define SOURCE2_NO_GLOBAL_NEW
#include <stdlib.h>

#include "source2/server_entities.h"
#include "source2/interfaces/ivengineserver2.h"

extern ConVar ent_steadystate_interval;  // src: server.dll:0x12899e0 ("ent_steadystate_interval")
extern ConVar ent_steadystate_batchsize; // src: server.dll:0x1289a70 ("ent_steadystate_batchsize")

static inline int ClampInt(int val, int minVal, int maxVal) {
    if (val > maxVal)
        return maxVal;
    if (val >= minVal)
        return val;
    return minVal;
}

// server.dll:0x8f3460 (328 B across 6 chunks: 0x8f3460, 0x8f3487, 0x8f3491, 0x8f34e7, 0x8f358d, 0x8f35a0)
int CBasePlayer::AvailableEntitySteadyState() {
    if (!m_iTeamNum || IsHLTV())
        return 0;

    int nAvailable = 1;
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime >= m_lastEntitySteadyState + ent_steadystate_interval.GetFloat()) {
        CEntityIndex nEntIndex = GetEntityIndex();
        const char* pszRate = engine->GetClientConVarValue(nEntIndex.Get(), "rate");
        if (pszRate) {
            int nRate = atoi(pszRate);
            if (nRate >= 5000) {
                nAvailable = ClampInt(ent_steadystate_batchsize.GetInt(), 0, 100);
                if (nRate < 20000) {
                    float flFraction = (static_cast<float>(nRate) - 5000.0f) / 15000.0f;
                    nAvailable = static_cast<int>(flFraction * static_cast<float>(nAvailable - 1) + 0.5f) + 1;
                }
            }
        }
        m_availableEntitySteadyState = nAvailable;
    } else {
        nAvailable = m_availableEntitySteadyState;
    }

    return nAvailable;
}
