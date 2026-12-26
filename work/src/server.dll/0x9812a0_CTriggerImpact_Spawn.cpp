// src: RTTI .?AVCTriggerImpact@@ (vtable server.dll:0xf88f28 slot 7); public Source SDK 2013 game/server/triggers.cpp
//      CTriggerImpact::Spawn with CTriggerMultiple::Spawn expanded.
#include "include/trigger_once_spawn.h"
#include "../../include/source2/server_trigger_impact.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseTrigger, m_bDisabled)

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }

// server.dll:0x9812a0 (205 B)
void CTriggerImpact::Spawn(const CEntityKeyValues* pKeyValues) {
    // Clamp date in case user made an error
    m_flNoise = fpmin(fpmax(m_flNoise, 0.0f), 1.0f);
    m_flViewkick = fpmin(fpmax(m_flViewkick, 0.0f), 1.0f);

    // Always start disabled
    SetNetworkVar<CBaseTrigger_NetworkVar_m_bDisabled>(m_bDisabled, true);

    // CTriggerMultiple::Spawn
    CollisionProp_UpdateCollision(&m_Collision);
    TriggerSpawnDetail::InitTrigger(this, const_cast<CEntityKeyValues*>(pKeyValues));
    TriggerSpawnDetail::SpawnTrigger(this, const_cast<CEntityKeyValues*>(pKeyValues));
    if (m_flWait == 0.0f) {
        m_flWait = 0.2f;
    }
    m_pfnTouch = &CTriggerMultiple::MultiTouch;
}
