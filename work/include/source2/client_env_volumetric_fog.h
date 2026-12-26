#pragma once
// src: RTTI (.?AVC_EnvVolumetricFogController@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EnvVolumetricFogController, sizeof 1368, 28 fields)
// Canonical Source 2 C_EnvVolumetricFogController header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_EnvVolumetricFogController;
struct inputdata_t;

struct CVolumetricFogManager {
    uint8_t m_Opaque00[0x28];                   // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque volumetric fog manager prefix before active controller (+0x28)
    C_EnvVolumetricFogController* m_pActive;    // +0x28
};
static_assert(offsetof(CVolumetricFogManager, m_pActive) == 0x28, "CVolumetricFogManager::m_pActive");

extern CVolumetricFogManager* g_pVolumetricFogManager; // src: client.dll:0x1161ee8

extern void VolFog_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

class C_EnvVolumetricFogController : public C_BaseEntity {
public:
    float m_flScattering;              // +0x04d8 (1240)
    float m_flAnisotropy;              // +0x04dc (1244)
    float m_flFadeSpeed;               // +0x04e0 (1248)
    float m_flDrawDistance;            // +0x04e4 (1252)
    float m_flFadeInStart;             // +0x04e8 (1256)
    float m_flFadeInEnd;               // +0x04ec (1260)
    float m_flIndirectStrength;        // +0x04f0 (1264)
    int32_t m_nIndirectTextureDimX;    // +0x04f4 (1268)
    int32_t m_nIndirectTextureDimY;    // +0x04f8 (1272)
    int32_t m_nIndirectTextureDimZ;    // +0x04fc (1276)
    Vector m_vBoxMins;                 // +0x0500 (1280)
    Vector m_vBoxMaxs;                 // +0x050c (1292)
    bool m_bActive;                    // +0x0518 (1304)
    uint8_t m_nAlign519[3];            // +0x0519..+0x051c
    float m_flStartAnisoTime;          // +0x051c (1308)
    float m_flStartScatterTime;        // +0x0520 (1312)
    float m_flStartDrawDistanceTime;   // +0x0524 (1316)
    float m_flStartAnisotropy;         // +0x0528 (1320)
    float m_flStartScattering;         // +0x052c (1324)
    float m_flStartDrawDistance;       // +0x0530 (1328)
    float m_flDefaultAnisotropy;       // +0x0534 (1332)
    float m_flDefaultScattering;       // +0x0538 (1336)
    float m_flDefaultDrawDistance;     // +0x053c (1340)
    bool m_bStartDisabled;             // +0x0540 (1344)
    bool m_bEnableIndirect;            // +0x0541 (1345)
    bool m_bIsMaster;                  // +0x0542 (1346)
    uint8_t m_nAlign543[5];            // +0x0543..+0x0548
    uint64_t m_hFogIndirectTexture;    // +0x0548 (1352)
    int32_t m_nForceRefreshCount;      // +0x0550 (1360)
    bool m_bFirstTime;                 // +0x0554 (1364)
    uint8_t m_nAlign555[3];            // +0x0555..+0x0558

    void OnSpawn(CEntityKeyValues* pKV); // slot 7, src: client.dll:0x2884c0 guess: name, as C_EnvSky::OnSpawn
    void UpdateOnRemove(); // src: client.dll:0x288cf0
    void InputSetToDefaults(inputdata_t& inputdata); // src: client.dll:0x288800 (str "InputSetToDefaults")
};
static_assert(offsetof(C_EnvVolumetricFogController, m_flScattering) == 0x4d8, "C_EnvVolumetricFogController::m_flScattering");
static_assert(offsetof(C_EnvVolumetricFogController, m_bActive) == 0x518, "C_EnvVolumetricFogController::m_bActive");
static_assert(offsetof(C_EnvVolumetricFogController, m_hFogIndirectTexture) == 0x548, "C_EnvVolumetricFogController::m_hFogIndirectTexture");
static_assert(sizeof(C_EnvVolumetricFogController) == 1368, "C_EnvVolumetricFogController size");
