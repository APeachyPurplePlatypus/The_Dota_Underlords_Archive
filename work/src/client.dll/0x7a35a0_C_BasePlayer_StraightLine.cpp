// src: RTTI (.?AVC_BasePlayer@@ & .?AVC_BaseViewModel@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BasePlayer & C_BaseViewModel straight-line virtual methods:
//   C_BasePlayer: IsObserverModeNone (0x7a35a0, 23 B), IsNotDeathCam (0x7db8f0, 24 B),
//     IsNotActiveWeapon (0x7b2ce0, 30 B), GetEyeAnglesCopy (0x7b28a0, 41 B),
//     SelectItem (0x7b2d00, 49 B), IsLocalClientPlayer (0x7df8a0, 52 B),
//     ShouldPredict (0x7dd030, 57 B), GetPlayerName (0x7da9c0, 65 B),
//     GetVehicleEntIndex (0x7dfaf0, 66 B).
//   C_BaseViewModel: AddEffects (0x7b72f0, 81 B), OnPostRestoreData (0x7edea0, 90 B),
//     Interpolate (0x7ede40, 94 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"

// client.dll:0x7a35a0 (23 B)
bool C_BasePlayer::IsObserverModeNone() {
    return GetObserverMode() == 0;
}

// client.dll:0x7db8f0 (24 B)
bool C_BasePlayer::IsNotDeathCam() {
    return GetObserverMode() != 2;
}

// client.dll:0x7b2ce0 (30 B)
bool C_BasePlayer::IsNotActiveWeapon(void* pWeapon) {
    return pWeapon != GetActiveWeapon();
}

// client.dll:0x7b28a0 (41 B)
QAngle C_BasePlayer::GetEyeAnglesCopy() {
    return EyeAngles();
}

// client.dll:0x7b2d00 (49 B)
void C_BasePlayer::SelectItem(const char* pszName) {
    if (!pszName) {
        return;
    }
    void* pWeapon = ResolveWeaponByName(pszName);
    if (pWeapon) {
        SelectWeaponItem(pWeapon);
    }
}

// client.dll:0x7df8a0 (52 B)
bool C_BasePlayer::IsLocalClientPlayer() {
    C_BasePlayer* pSelf = this;
    return pSelf && pSelf->IsPlayer() && pSelf->m_bIsLocalPlayer;
}

// client.dll:0x7dd030 (57 B)
bool C_BasePlayer::ShouldPredict() {
    C_BasePlayer* pSelf = this;
    if (pSelf && pSelf->IsPlayer() && pSelf->m_bIsLocalPlayer) {
        return true;
    }
    return BasePlayerShouldPredict();
}

// client.dll:0x7da9c0 (65 B)
const char* C_BasePlayer::GetPlayerName() {
    if (g_pPlayerResource) {
        int32_t nIdx;
        QueryEntityIndex(&nIdx);
        return g_pPlayerResource->GetPlayerName(nIdx);
    }
    return "";
}

// client.dll:0x7dfaf0 (66 B)
EntIndex_t C_BasePlayer::GetVehicleEntIndex() {
    C_BaseEntity* pVeh = GetVehicleEntity();
    if (pVeh) {
        int32_t nIdx;
        pVeh->QueryEntityIndex(&nIdx);
        return EntIndex_t(nIdx);
    }
    return EntIndex_t(-1);
}

// client.dll:0x7b72f0 (81 B)
void C_BaseViewModel::AddEffects(uint32_t nEffects) {
    SetEffects(m_fEffects | nEffects);
    if (m_fEffects & 0x04u) {
        AddToEntityList(0, 0);
    }
    if (nEffects & 0x20u) {
        OnShadowEffectChanged();
    }
}

// client.dll:0x7edea0 (90 B)
bool C_BaseViewModel::OnPostRestoreData() {
    BasePostRestore();
    InterpolateViewModel(ReadClientFrameTime());
    return true;
}

// client.dll:0x7ede40 (94 B)
void C_BaseViewModel::Interpolate() {
    InterpolateViewModel(ReadClientCurTime());
}
