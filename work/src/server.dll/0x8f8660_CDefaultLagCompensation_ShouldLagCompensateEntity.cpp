// src: RTTI (.?AVCDefaultLagCompensation@@, server.dll vtable 0xf5dfd0 slot 0, 0x8f8660, 172 B)
//      disasm server.dll:0x8f8660; calls CBasePlayer::WantsLagCompensationOnEntity (slot 391, +0xc38)
//      and CGameSceneNode::UpdateWorldSpace (server.dll:0x0b49a0).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_default_lag_compensation.h"
#include "../../include/source2/mathlib/vector_inlines.h"

// src: guess - checks whether an entity should be lag-compensated for the current player
bool CDefaultLagCompensation::ShouldLagCompensateEntity(CBaseEntity* pEntity) {
    if (!m_pCurrentPlayer->WantsLagCompensationOnEntity(pEntity, m_pUserCmd, m_pEntityTransmitBits)) {
        return false;
    }

    if (m_flMaxDistance != 0.0f) {
        if (m_vViewOrigin.DistTo(pEntity->m_pGameSceneNode->GetAbsOrigin()) > m_flMaxDistance + 1024.0f) {
            return false;
        }
    }

    return true;
}
