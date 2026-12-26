#pragma once
// src: RTTI (.?AVCEnvCubemapFog@@ in server.dll); schema (work/schemas/server.dll.json: 0x470, 11 fields, base CBaseEntity);
//      initial values: the constructor expanded in the schema class operation server.dll:0x3b5380.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "resource_strong_handle.h"

class CEnvCubemapFog : public CBaseEntity {
public:
    float m_flEndDistance = 0.0f;                                       // +0x440
    float m_flStartDistance = 0.0f;                                     // +0x444
    float m_flFogFalloffExponent = 0.0f;                                // +0x448
    float m_flFogHeightWidth = 0.0f;                                    // +0x44c
    float m_flFogHeightStart = 0.0f;                                    // +0x450
    float m_flFogHeightExponent = 0.0f;                                 // +0x454
    float m_flLODBias = 0.0f;                                           // +0x458
    bool m_bActive = false;                                             // +0x45c
    bool m_bStartDisabled = false;                                      // +0x45d
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogCubemapTexture; // +0x460
    bool m_bFirstTime = true;                                           // +0x468
};
static_assert(offsetof(CEnvCubemapFog, m_bActive) == 0x45c, "CEnvCubemapFog::m_bActive");
static_assert(offsetof(CEnvCubemapFog, m_hFogCubemapTexture) == 0x460, "CEnvCubemapFog::m_hFogCubemapTexture");
static_assert(sizeof(CEnvCubemapFog) == 0x470, "CEnvCubemapFog size");
