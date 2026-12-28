// src: RTTI (.?AVCEnvTilt@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_tilt.h);
//      public Source SDK game/server/env_tilt.cpp CEnvTilt::ApplyTilt;
//      calls CGameSceneNode::UpdateWorldSpace (server.dll:0x0b49a0),
//            UTIL_ScreenTilt (server.dll:0x9896d0).
// Reconstructed Source 2 server CEnvTilt::ApplyTilt (server.dll:0x833ef0, 592 B across 5 chunks).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_env_tilt.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0x833ef0 (592 B, 5 chunks)
void CEnvTilt::ApplyTilt(int32_t nCommand)
{
    if ((m_spawnflags & 0x60u) == 0x60u) {
        return;
    }

    float flRadius = ((m_spawnflags & 1u) != 0) ? 0.0f : m_Radius;
    QAngle angTilt = m_pGameSceneNode->GetAbsAngles();
    angTilt.y = 0.0f;
    const Vector& vecOrigin = m_pGameSceneNode->GetAbsOrigin();
    bool bEaseInOut = (m_spawnflags & 0x80u) != 0;
    float flTiltTime = m_TiltTime;
    float flDuration = m_Duration;

    for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (!pPlayer) {
            continue;
        }
        if (flRadius != 0.0f) {
            Vector vecDelta = pPlayer->WorldSpaceCenter() - vecOrigin;
            if (vecDelta.Length() > flRadius) {
                continue;
            }
        }
        UTIL_ScreenTilt(pPlayer, angTilt, flDuration, flTiltTime, nCommand, bEaseInOut);
    }
}
