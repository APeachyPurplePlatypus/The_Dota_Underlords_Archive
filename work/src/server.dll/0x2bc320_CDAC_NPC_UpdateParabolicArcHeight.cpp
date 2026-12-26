// src: guess - CDAC_NPC parabolic arc vertical position update (callers server.dll:0xf5bc4, 0x105007, 0x1183bd, 0x2fca4c, 0x3087c4);
//      schema CBaseEntity::m_pGameSceneNode (+0x1a0), CGameSceneNode::m_vecAbsOrigin (+0x108);
//      callees server.dll:0x0b49a0, 0x759bd0.
#include "include/dac_modifier_events.h"
#include "include/nc1_dac_npc_callees.h"

// server.dll:0x2bc320 (256 B)
bool UpdateParabolicArcHeight(CDAC_NPC* pUnit, float flStartZ, float flElapsed, float flDuration, float flPeakHeight)
{
    float flInitialVelZ = (flPeakHeight * 4.0f) / flDuration;
    float flGravity = (flInitialVelZ + flInitialVelZ) / flDuration;

    Vector vecOrigin = pUnit->m_pGameSceneNode->GetAbsOrigin();
    vecOrigin.z = (flStartZ + flInitialVelZ * flElapsed) - (0.5f * flGravity) * (flElapsed * flElapsed);

    bool bLanded = false;
    if (vecOrigin.z <= 0.0f && (flInitialVelZ - flGravity * flElapsed) < 0.0f) {
        vecOrigin.z = 0.0f;
        bLanded = true;
    }

    SetAbsOrigin(pUnit, vecOrigin);
    return bLanded;
}
