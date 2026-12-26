// src: public Source SDK game/shared/particlesystemquery.cpp CParticleSystemQuery; RTTI .?AVCParticleSystemQuery@@ slots 10 and 11.
#include "source2/server_particle_system_query.h"
#include "source2/server_local_player.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: server.dll:0xb88db0

// guess: name (the test of public Source SDK ai_basenpc.h AI_GetSinglePlayer)
inline bool IsSinglePlayerGame() { return gpGlobals && gpGlobals->m_nMaxClients == 1; }

inline void CBasePlayer::CacheVehicleView() {
    if (m_nVehicleViewSavedFrame == gpGlobals->m_nFrameCount)
        return;

    IPlayerVehicle* pVehicle = static_cast<const CBasePlayer*>(this)->GetVehicle();
    if (pVehicle) {
        int nRole = pVehicle->GetPassengerRole(this);

        // Get our view for this frame
        pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
        m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
    }
}

// Returns eye vectors
inline void CBasePlayer::EyeVectors(Vector* pForward, Vector* pRight, Vector* pUp) {
    if (static_cast<const CBasePlayer*>(this)->GetVehicle()) {
        // Cache or retrieve our calculated position in the vehicle
        CacheVehicleView();
        AngleVectors(m_vecVehicleViewAngles, pForward, pRight, pUp);
    } else {
        AngleVectors(EyeAngles(), pForward, pRight, pUp);
    }
}

// server.dll:0x89de30 (166 B, slot 10)
Vector CParticleSystemQuery::GetLocalPlayerPos() {
    CBasePlayer* pPlayer = m_nMode == 0 && IsSinglePlayerGame() ? WorldPlayerByIndex(1) : nullptr;
    if (!pPlayer)
        return vec3_origin;
    return pPlayer->WorldSpaceCenter();
}

// server.dll:0x89dee0 (499 B, slot 11)
void CParticleSystemQuery::GetLocalPlayerEyeVectors(Vector* pForward, Vector* pLeft, Vector* pUp) {
    CBasePlayer* pPlayer = m_nMode == 0 && IsSinglePlayerGame() ? WorldPlayerByIndex(1) : nullptr;
    if (pPlayer) {
        pPlayer->EyeVectors(pForward, pLeft, pUp);
        pLeft->Negate();
        return;
    }
    *pForward = vec3_origin;
    *pLeft = vec3_origin;
    *pUp = vec3_origin;
}
