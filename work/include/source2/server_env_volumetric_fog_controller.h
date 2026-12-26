#pragma once
// src: RTTI (.?AVCEnvVolumetricFogController@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvVolumetricFogController 0x4c0 [28 fields], base CBaseEntity 0x440);
//      the networked members and their offsets: the constructor server.dll:0x3c83f0 reports 0x480 and 0x484..0x494 before the store.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"
#include "server_networkvector.h"
#include "resource_strong_handle.h"

void* operator new(size_t nSize);                        // src: server.dll:0xb7eff0
void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ---- CEnvVolumetricFogController (schema server.dll.json: sizeof 0x4c0, 28 fields, base CBaseEntity 0x440) ----
class CEnvVolumetricFogController : public CBaseEntity {
public:
    typedef CEnvVolumetricFogController ThisClass;

    CEnvVolumetricFogController(); // server.dll:0x3c83f0
    CNetworkVar(float, m_flScattering);                                    // +0x440
    CNetworkVar(float, m_flAnisotropy);                                    // +0x444
    float m_flFadeSpeed;                                                   // +0x448
    CNetworkVar(float, m_flDrawDistance);                                  // +0x44c
    float m_flFadeInStart;                                                 // +0x450
    float m_flFadeInEnd;                                                   // +0x454
    float m_flIndirectStrength;                                            // +0x458
    int32_t m_nIndirectTextureDimX;                                        // +0x45c
    int32_t m_nIndirectTextureDimY;                                        // +0x460
    int32_t m_nIndirectTextureDimZ;                                        // +0x464
    CNetworkVector(m_vBoxMins);                                            // +0x468
    CNetworkVector(m_vBoxMaxs);                                            // +0x474
    CNetworkVar(bool, m_bActive);                                          // +0x480
    CNetworkVar(float, m_flStartAnisoTime);                                // +0x484
    CNetworkVar(float, m_flStartScatterTime);                              // +0x488
    CNetworkVar(float, m_flStartDrawDistanceTime);                         // +0x48c
    CNetworkVar(float, m_flStartAnisotropy);                               // +0x490
    CNetworkVar(float, m_flStartScattering);                               // +0x494
    CNetworkVar(float, m_flStartDrawDistance);                             // +0x498
    CNetworkVar(float, m_flDefaultAnisotropy);                             // +0x49c
    CNetworkVar(float, m_flDefaultScattering);                             // +0x4a0
    CNetworkVar(float, m_flDefaultDrawDistance);                           // +0x4a4
    bool m_bStartDisabled;                                                 // +0x4a8
    bool m_bEnableIndirect;                                                // +0x4a9
    bool m_bIsMaster;                                                      // +0x4aa
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogIndirectTexture;  // +0x4b0
    int32_t m_nForceRefreshCount;                                          // +0x4b8
    bool m_bFirstTime;                                                     // +0x4bc
};
static_assert(offsetof(CEnvVolumetricFogController, m_flScattering) == 0x440, "m_flScattering");
static_assert(offsetof(CEnvVolumetricFogController, m_vBoxMins) == 0x468, "m_vBoxMins");
static_assert(offsetof(CEnvVolumetricFogController, m_bActive) == 0x480, "m_bActive");
static_assert(offsetof(CEnvVolumetricFogController, m_bIsMaster) == 0x4aa, "m_bIsMaster");
static_assert(offsetof(CEnvVolumetricFogController, m_hFogIndirectTexture) == 0x4b0, "m_hFogIndirectTexture");
static_assert(offsetof(CEnvVolumetricFogController, m_bFirstTime) == 0x4bc, "m_bFirstTime");
static_assert(sizeof(CEnvVolumetricFogController) == 0x4c0, "CEnvVolumetricFogController size");
