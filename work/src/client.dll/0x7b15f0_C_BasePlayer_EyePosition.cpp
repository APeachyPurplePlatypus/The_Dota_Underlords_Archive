// src: RTTI .?AVC_BasePlayer@@ slot 169 (+0x548); public Source SDK game/client/c_baseplayer.cpp C_BasePlayer::EyePosition, CacheVehicleView.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "source2/client_vehicle.h"
#include "source2/mathlib/vector_inlines.h"

extern CGlobalVarsClient* gpGlobals;       // src: client.dll:0x105fa28
extern Vector g_vecMainViewOrigin[]; // src: client.dll:0x1179d78 (Source SDK view.cpp MainViewOrigin)

enum {
    OBS_MODE_NONE = 0,
    OBS_MODE_CHASE = 5,
};

inline IClientVehicle* C_BasePlayer::GetVehicle() {
    C_BaseEntity* pVehicleEnt = GameEntityFromHandle(m_hVehicle);
    return pVehicleEnt ? pVehicleEnt->GetClientVehicle() : nullptr;
}

inline void C_BasePlayer::CacheVehicleView() {
    if (m_nVehicleViewSavedFrame == gpGlobals->m_nFrameCount)
        return;

    IClientVehicle* pVehicle = GetVehicle();
    if (pVehicle != nullptr) {
        int nRole = pVehicle->GetPassengerRole(this);
        pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
        m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
    }
}

// client.dll:0x7b15f0 (751 B)
Vector C_BasePlayer::EyePosition() {
    if (GetVehicle()) {
        CacheVehicleView();
        return m_vecVehicleViewOrigin;
    }

    if (GetObserverMode() != OBS_MODE_NONE && m_iObserverMode == OBS_MODE_CHASE && IsPlayer() && m_bIsLocalPlayer) {
        return g_vecMainViewOrigin[m_nSplitScreenSlot];
    }

    C_BaseEntity* pViewEntity = GameEntityFromHandle(m_hViewEntity);
    if (pViewEntity) {
        return pViewEntity->GetRenderOrigin(); // slot 169 (+0x548) = EyePosition in public SDK
    }

    const Vector& vecOrigin = m_pGameSceneNode->GetAbsOrigin();
    return vecOrigin + GetViewOffset();
}
