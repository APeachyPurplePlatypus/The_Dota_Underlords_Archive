// src: public Source SDK 2013 game/client/c_baseplayer.cpp (CalcVehicleView, CacheVehicleView) and
//      game/shared/baseplayer_shared.cpp (GetVehicle); called by C_BasePlayer::CalcView client.dll:0x7b3d90
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "source2/client_vehicle.h"
#include "source2/client_vieweffects.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/convar.h"

extern ConVar sv_rollangle;          // src: client.dll:0x1173f40
extern ConVar sv_rollspeed;          // src: client.dll:0x1173eb0
extern bool g_bInPrediction;         // guess: name; client.dll:0x10aeb04
extern CGlobalVarsClient* gpGlobals; // src: client.dll:0x105fa28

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

        // Get our view for this frame
        pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
        m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
    }
}

// client.dll:0x7b4820 (980 B)
void C_BasePlayer::CalcVehicleView(IClientVehicle* pVehicle, Vector& eyeOrigin, QAngle& eyeAngles, float& zNear, float& zFar, float& fov) {
    // Initialize with default origin + angles
    CacheVehicleView();
    eyeOrigin = m_vecVehicleViewOrigin;
    eyeAngles = m_vecVehicleViewAngles;

    fov = GetFOV();

    // Allows the vehicle to change the clip planes
    pVehicle->GetVehicleClipPlanes(zNear, zFar);

    // Snack on the origin + angles
    if (m_MoveType != 8) // MOVETYPE_NOCLIP
        eyeAngles[2] += CalcRoll(m_pGameSceneNode->GetAbsAngles(), GetAbsVelocity(), sv_rollangle.GetFloat(), sv_rollspeed.GetFloat());

    // Apply punch angle
    eyeAngles += m_Local.m_vecPunchAngle.Get();

    if (!g_bInPrediction) {
        // Shake it up baby!
        GetViewEffects()->CalcShake();
        GetViewEffects()->ApplyShake(eyeOrigin, eyeAngles, 1.0f);
    }
}
