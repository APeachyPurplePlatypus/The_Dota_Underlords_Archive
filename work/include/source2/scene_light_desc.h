#pragma once
// src: guess - scene light descriptor populated by CLightComponent::PopulateLightDesc
//      (client.dll:0x24f750, server.dll:0x0a98a0, sizeof = 0x104);
//      constructed on stack by C_LightEntity::ComputeWorldSpaceSurroundingBox (client.dll:0x28e130)
//      and CLightEntity::ComputeWorldSpaceSurroundingBox (server.dll:0x3ced70).

#include <stdint.h>
#include <string.h>

#include "mathlib/vector.h"

struct SceneLightDesc_t {
    int32_t m_Type;                        // +0x00
    Vector m_Color;                        // +0x04
    Vector m_DirectColor;                  // +0x10
    float m_flRange;                       // +0x1c
    float m_flFalloff;                     // +0x20
    float m_flAttenuation0;                // +0x24
    float m_flAttenuation1;                // +0x28
    float m_flAttenuation2;                // +0x2c
    float m_flTheta;                       // +0x30
    float m_flPhi;                         // +0x34
    uint32_t m_lightCookie;                // +0x38
    float m_flRadius;                      // +0x3c
    float m_flSourceSize;                  // +0x40
    bool m_bCastShadows;                   // +0x44
    int32_t m_nShadowWidth;                // +0x48
    int32_t m_nShadowHeight;               // +0x4c
    int32_t m_nCascades;                   // +0x50
    float m_flShadowCascadeDistance[4];    // +0x54
    int32_t m_nShadowCascadeResolution[4]; // +0x64
    bool m_bUsesIndexedBakedLighting;      // +0x74
    int32_t m_nBakeLightIndex;             // +0x78
    float m_flBakeLightIndexScale;         // +0x7c
    int32_t m_nFogLightingMode;            // +0x80
    bool m_bRenderDiffuse;                 // +0x84
    bool m_bRenderSpecular;                // +0x85
    bool m_bRenderTransmissive;            // +0x86
    int32_t m_nPriority;                   // +0x88
    uint32_t m_nLightGroupHash;            // +0x8c
    float m_flFadeMinDist;                 // +0x90
    float m_flFadeMaxDist;                 // +0x94
    float m_flOrthoLightWidth;             // +0x98
    float m_flOrthoLightHeight;            // +0x9c
    int32_t m_nAreaLightShape;             // +0xa0
    float m_flFogContributionStrength;     // +0xa4
    float m_flNearClipPlane;               // +0xa8
    Vector m_vPosition;                    // +0xac
    Vector m_vDirection;                   // +0xb8
    Vector m_vUp;                          // +0xc4
    float m_flPrecomputedMaxRange;         // +0xd0
    Vector m_vPrecomputePosition;          // +0xd4
    uint32_t m_nLightStyle;                // +0xe0
    uint32_t m_nFlags;                     // +0xe4
    uint32_t m_nCookieFlags;               // +0xe8
    Vector m_vBoundsMins;                  // +0xec
    Vector m_vBoundsMaxs;                  // +0xf8

    SceneLightDesc_t() {
        m_Type = 0;
        m_Color.Init(0.0f, 0.0f, 0.0f);
        m_DirectColor.Init(0.0f, 0.0f, 0.0f);
        m_flRange = 0.0f;
        m_flFalloff = 0.0f;
        m_flAttenuation0 = 0.0f;
        m_flAttenuation1 = 0.0f;
        m_flAttenuation2 = 0.0f;
        m_flTheta = 0.0f;
        m_flPhi = 0.0f;
        m_lightCookie = 0;
        m_flRadius = 0.0f;
        m_flSourceSize = 0.0f;
        m_bCastShadows = true;
        m_nShadowWidth = 0;
        m_nShadowHeight = 0;
        m_nCascades = 1;
        memset(m_flShadowCascadeDistance, 0, sizeof(m_flShadowCascadeDistance));
        memset(m_nShadowCascadeResolution, 0, sizeof(m_nShadowCascadeResolution));
        m_nBakeLightIndex = -1;
        m_flBakeLightIndexScale = 1.0f;
        m_nFogLightingMode = 0;
        m_bUsesIndexedBakedLighting = true;
        m_bRenderDiffuse = true;
        m_bRenderSpecular = true;
        m_bRenderTransmissive = true;
        m_nPriority = 0;
        m_nLightGroupHash = 0;
        m_flFadeMinDist = 0.0f;
        m_flFadeMaxDist = 0.0f;
        m_flOrthoLightWidth = 0.0f;
        m_flOrthoLightHeight = 0.0f;
        m_nAreaLightShape = 0;
        m_flFogContributionStrength = 1.0f;
        m_flNearClipPlane = 1.0f;
        m_vPosition.Init(0.0f, 0.0f, 0.0f);
        m_vDirection.Init(0.0f, 0.0f, 0.0f);
        m_flPrecomputedMaxRange = 0.0f;
        m_vPrecomputePosition.Init(0.0f, 0.0f, 0.0f);
        m_nLightStyle = 0;
        m_nFlags = 0;
        m_vUp.Init(0.0f, 0.0f, 0.0f);
        m_nCookieFlags = 0;
        m_vBoundsMins = vec3_origin;
        m_vBoundsMaxs = vec3_origin;
    }
};
static_assert(sizeof(SceneLightDesc_t) == 0x104, "SceneLightDesc_t size");
