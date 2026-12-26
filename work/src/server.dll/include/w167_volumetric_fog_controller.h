#pragma once
// src: RTTI CEnvVolumetricFogController; schema (work/schemas/server.dll.json: 0x4c0, 28 fields, base CBaseEntity 0x440),
//      fields up to m_flDefaultDrawDistance; datadesc at server.dll:0x3c7330 ("SetToDefaults").
// Same networked-field form as w145_volfog.h (CNetworkVarBase wrappers of w145_netvar.h, used by the recorded
// timed-blend inputs of this class), extended by the three default values the SetToDefaults input restores.
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

// Current server time (0 before the globals exist).
inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

class CEnvVolumetricFogController : public CBaseEntity {
public:
    void InputSetToDefaults(CEntityInputData& inputdata); // src: str "SetToDefaults" (datadesc), server.dll:0x3c8c00

    CNetworkVarBase<float, CEnvVolumetricFogController, 0x440> m_flScattering;          // +0x440
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x444> m_flAnisotropy;          // +0x444
    float m_flFadeSpeed;                                                                // +0x448
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x44c> m_flDrawDistance;        // +0x44c
    float m_flFadeInStart;                                                              // +0x450
    float m_flFadeInEnd;                                                                // +0x454
    float m_flIndirectStrength;                                                         // +0x458
    int32_t m_nIndirectTextureDimX;                                                     // +0x45c
    int32_t m_nIndirectTextureDimY;                                                     // +0x460
    int32_t m_nIndirectTextureDimZ;                                                     // +0x464
    Vector m_vBoxMins;                                                                  // +0x468
    Vector m_vBoxMaxs;                                                                  // +0x474
    bool m_bActive;                                                                     // +0x480
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x484> m_flStartAnisoTime;      // +0x484
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x488> m_flStartScatterTime;    // +0x488
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x48c> m_flStartDrawDistanceTime; // +0x48c
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x490> m_flStartAnisotropy;     // +0x490
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x494> m_flStartScattering;     // +0x494
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x498> m_flStartDrawDistance;   // +0x498
    float m_flDefaultAnisotropy;                                                        // +0x49c
    float m_flDefaultScattering;                                                        // +0x4a0
    float m_flDefaultDrawDistance;                                                      // +0x4a4
};
static_assert(offsetof(CEnvVolumetricFogController, m_vBoxMins) == 0x468, "m_vBoxMins");
static_assert(offsetof(CEnvVolumetricFogController, m_flStartDrawDistance) == 0x498, "m_flStartDrawDistance");
static_assert(offsetof(CEnvVolumetricFogController, m_flDefaultDrawDistance) == 0x4a4, "m_flDefaultDrawDistance");
