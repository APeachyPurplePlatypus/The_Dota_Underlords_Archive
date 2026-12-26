// src: RTTI (.?AVCBasePlayer@@ in server.dll), public Source SDK game/server/player.cpp
//      (CBasePlayer::GetFOV, CacheVehicleView, GetDefaultFOV, SimpleSplineRemapValClamped).
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBasePlayer, m_iFOVStart)

static inline float SimpleSpline(float value) {
    float valueSquared = value * value;
    return (3.0f * valueSquared - 2.0f * valueSquared * value);
}

static inline float SimpleSplineRemapValClamped(float val, float A, float B, float C, float D) {
    if (A == B)
        return val >= B ? D : C;
    float cVal = (val - A) / (B - A);
    if (cVal < 0.0f) cVal = 0.0f;
    if (cVal > 1.0f) cVal = 1.0f;
    return C + SimpleSpline(cVal) * (D - C);
}

int CBasePlayer::GetDefaultFOV() const {
    int iFOV = m_iDefaultFOV;
    if (iFOV == 0) {
        iFOV = g_pGameRules->DefaultFOV();
    }
    return iFOV;
}

// server.dll:0x8f20b0 (459 B)
float CBasePlayer::GetFOV() {
    float flFOV;
    if (static_cast<const CBasePlayer*>(this)->GetVehicle() != nullptr) {
        if (m_nVehicleViewSavedFrame != gpGlobals->m_nFrameCount) {
            IPlayerVehicle* pVehicle = static_cast<const CBasePlayer*>(this)->GetVehicle();
            if (pVehicle != nullptr) {
                int nRole = pVehicle->GetPassengerRole(this);
                pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
                m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
            }
        }
        flFOV = m_flVehicleViewFOV;
        if (flFOV == 0.0f) {
            flFOV = static_cast<float>(GetDefaultFOV());
        }
    } else {
        flFOV = static_cast<float>(GetDefaultFOV());
    }

    if (m_iFOV != 0) {
        flFOV = static_cast<float>(static_cast<uint32_t>(m_iFOV));
    }

    if (m_Local.m_flFOVRate != 0.0f) {
        CGlobalVarsBase* pGlobals = gpGlobals;
        float flCurTime;
        if (!pGlobals) {
            flCurTime = 0.0f;
        } else {
            flCurTime = pGlobals->GetCurTime();
        }
        float flDeltaTime = flCurTime - m_flFOVTime;
        float flFrac = flDeltaTime / m_Local.m_flFOVRate;
        if (flFrac >= 1.0f) {
            SetNetworkVar<CBasePlayer_NetworkVar_m_iFOVStart>(m_iFOVStart, static_cast<int32_t>(static_cast<uint32_t>(flFOV)));
            return flFOV;
        }
        flFOV = SimpleSplineRemapValClamped(flFrac, 0.0f, 1.0f, static_cast<float>(static_cast<uint32_t>(m_iFOVStart)), flFOV);
    }

    return flFOV;
}
