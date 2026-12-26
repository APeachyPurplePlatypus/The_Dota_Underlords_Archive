// src: RTTI (.?AVCEnvVolumetricFogController@@); schema (work/schemas/server.dll.json: CEnvVolumetricFogController 0x4c0);
//      vtable slot 7 (Spawn); server.dll:0x3c8720 (590 B) CEnvVolumetricFogController::Spawn.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w145_netvar.h"

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

class CEnvVolumetricFogController : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // src: RTTI vtable slot 7, server.dll:0x3c8720

    CNetworkVarBase<float, CEnvVolumetricFogController, 0x440> m_flScattering;            // +0x440
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x444> m_flAnisotropy;            // +0x444
    float m_flFadeSpeed;                                                                  // +0x448
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x44c> m_flDrawDistance;          // +0x44c
    float m_flFadeInStart;                                                                // +0x450
    float m_flFadeInEnd;                                                                  // +0x454
    float m_flIndirectStrength;                                                           // +0x458
    int32_t m_nIndirectTextureDimX;                                                       // +0x45c
    int32_t m_nIndirectTextureDimY;                                                       // +0x460
    int32_t m_nIndirectTextureDimZ;                                                       // +0x464
    Vector m_vBoxMins;                                                                    // +0x468
    Vector m_vBoxMaxs;                                                                    // +0x474
    CNetworkVarBase<bool, CEnvVolumetricFogController, 0x480> m_bActive;                  // +0x480
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x484> m_flStartAnisoTime;        // +0x484
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x488> m_flStartScatterTime;      // +0x488
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x48c> m_flStartDrawDistanceTime; // +0x48c
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x490> m_flStartAnisotropy;       // +0x490
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x494> m_flStartScattering;       // +0x494
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x498> m_flStartDrawDistance;     // +0x498
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x49c> m_flDefaultAnisotropy;     // +0x49c
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x4a0> m_flDefaultScattering;     // +0x4a0
    CNetworkVarBase<float, CEnvVolumetricFogController, 0x4a4> m_flDefaultDrawDistance;   // +0x4a4
    bool m_bStartDisabled;                                                                // +0x4a8
    bool m_bEnableIndirect;                                                               // +0x4a9
    const void* m_hFogIndirectTexture;                                                    // +0x4b0
    float m_flForceRefreshCount;                                                          // +0x4b8
    bool m_bFirstTime;                                                                    // +0x4bc
};
static_assert(offsetof(CEnvVolumetricFogController, m_bActive) == 0x480, "m_bActive");
static_assert(offsetof(CEnvVolumetricFogController, m_flDefaultAnisotropy) == 0x49c, "m_flDefaultAnisotropy");
static_assert(offsetof(CEnvVolumetricFogController, m_bStartDisabled) == 0x4a8, "m_bStartDisabled");
static_assert(offsetof(CEnvVolumetricFogController, m_bFirstTime) == 0x4bc, "m_bFirstTime");
static_assert(sizeof(CEnvVolumetricFogController) == 0x4c0, "CEnvVolumetricFogController size");

// server.dll:0x3c8720 (590 B)
void CEnvVolumetricFogController::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    m_flDefaultScattering.Set(m_flScattering.Get());
    m_flDefaultAnisotropy.Set(m_flAnisotropy.Get());
    m_flDefaultDrawDistance.Set(m_flDrawDistance.Get());
    m_bActive.Set(!m_bStartDisabled);
    m_flStartScatterTime.Set(CurTime() - m_flFadeSpeed);
    m_flStartAnisoTime.Set(CurTime() - m_flFadeSpeed);
    m_flStartDrawDistanceTime.Set(CurTime() - m_flFadeSpeed);
}
