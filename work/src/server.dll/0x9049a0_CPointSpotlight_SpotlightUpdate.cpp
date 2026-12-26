// src: public Source SDK 2013 game/server/point_spotlight.cpp CPointSpotlight::SpotlightUpdate; called by SpotlightThink
//      (server.dll:0x9034d0)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_point_spotlight.h"
#include "source2/server_spotlight_end.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_entity_handle_lookup.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // src: imp:tier0.dll!DevWarning (0xc4c840)

// src: public Source SDK baseentity_shared.h GetAbsOrigin; the scene node brings its transform up to date first
inline const Vector& GetAbsOrigin(CBaseEntity* pEntity) {
    return pEntity->m_pGameSceneNode->GetAbsOrigin();
}

inline CSpotlightEnd* GetSpotlightEnd(const CBaseHandle& hTarget) {
    return static_cast<CSpotlightEnd*>(EntityOfHandle(hTarget));
}

// server.dll:0x9049a0 (1660 B)
void CPointSpotlight::SpotlightUpdate() {
    //  Check if we need to create, destroy or update
    if (EntityOfHandle(m_hSpotlight) == nullptr) {
        if (m_bSpotlightOn)
            SpotlightCreate();
        else
            return;
    } else if (!m_bSpotlightOn) {
        SpotlightDestroy();
        return;
    }

    if (GetSpotlightEnd(m_hSpotlightTarget) == nullptr) {
        DevWarning("**Attempting to update point_spotlight but target ent is NULL\n");
        SpotlightDestroy();
        SpotlightCreate();
        if (GetSpotlightEnd(m_hSpotlightTarget) == nullptr)
            return;
    }

    m_vSpotlightCurrentPos = SpotlightCurrentPos();

    //  Update spotlight target velocity
    Vector vTargetDir = m_vSpotlightCurrentPos - GetAbsOrigin(GetSpotlightEnd(m_hSpotlightTarget));
    float vTargetDist = vTargetDir.Length();

    // If we haven't moved at all, don't recompute
    if (vTargetDist < 1) {
        GetSpotlightEnd(m_hSpotlightTarget)->SetAbsVelocity(vec3_origin);
        return;
    }

    Vector vecNewVelocity = vTargetDir;
    VectorNormalize(vecNewVelocity);
    vecNewVelocity *= (10 * vTargetDist);

    // If a large move is requested, just jump to final spot as we probably hit a discontinuity
    if (vecNewVelocity.Length() > 200) {
        VectorNormalize(vecNewVelocity);
        vecNewVelocity *= 200;
        VectorNormalize(vTargetDir);
        GetSpotlightEnd(m_hSpotlightTarget)->m_pGameSceneNode->SetAbsOrigin(m_vSpotlightCurrentPos);
    }
    GetSpotlightEnd(m_hSpotlightTarget)->SetAbsVelocity(vecNewVelocity);
    GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightOrg = GetAbsOrigin(this);

    // Avoid sudden change in where beam fades out when cross disconinuities
    VectorSubtract(GetAbsOrigin(GetSpotlightEnd(m_hSpotlightTarget)), GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightOrg,
                   GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightDir);
    float flBeamLength = VectorNormalize(GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightDir);
    m_flSpotlightCurLength = (0.60 * m_flSpotlightCurLength) + (0.4 * flBeamLength);

    ComputeRenderInfo();
}
