#pragma once
// src: RTTI (.?AVCDAC_PortraitWorldRenderer@@ in client.dll:0x1f0d60, 0x1f38d0)
// Canonical Source 2 CDAC_PortraitWorldRenderer header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class IPortraitRenderResource {
public:
    virtual void v00();
    virtual void Release(); // slot 1 (+0x08)
};

struct CPortraitViewportRect {
    int32_t m_nVersion; // +0x00
    int32_t m_nX;       // +0x04
    int32_t m_nY;       // +0x08
    int32_t m_nWidth;   // +0x0c
    int32_t m_nHeight;  // +0x10
    float m_flMinZ;     // +0x14
    float m_flMaxZ;     // +0x18
};
static_assert(sizeof(CPortraitViewportRect) == 0x1c, "CPortraitViewportRect size");

struct CPortraitRenderParams {
    uint8_t m_Opaque00[0x10];      // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque portrait render params prefix before viewport (+0x10)
    CPortraitViewportRect m_Rect;  // +0x10..+0x2c
};
static_assert(offsetof(CPortraitRenderParams, m_Rect) == 0x10, "CPortraitRenderParams::m_Rect");

struct CPortraitWorldSubState {
    uint8_t m_Opaque00[0x958]; // +0x00..+0x958 // RULE-EXCEPTION: filler-member, opaque portrait world state subobject (sizeof 0x958)

    ~CPortraitWorldSubState(); // src: client.dll:0x1f0dc0
};
static_assert(sizeof(CPortraitWorldSubState) == 0x958, "CPortraitWorldSubState size");

// Alignment inferred from the 0x9c0 allocation and the world state at +0x30.
class alignas(16) CDAC_PortraitWorldRenderer {
public:
    // src: str - CDAC_UI_ScenePanel::BSetProperty, client.dll:0x1f0160
    int32_t m_nVersion; // +0x08, initialized to 1
    int32_t m_nField0C;
    bool m_bParticleOnly; // +0x10
    bool m_bRenderDeferred;
    bool m_bField12;
    bool m_bField13;
    bool m_bRenderShadows;
    bool m_bClearDepth;
    bool m_bField16;
    bool m_bField17;
    bool m_bForceHighLOD;
    bool m_bAntialias;
    float m_flGlowSize; // +0x1c
    void* m_pRenderTarget;                  // +0x020
    uint64_t m_nReserved28;                 // +0x028
    CPortraitWorldSubState m_WorldState;    // +0x030..+0x988
    IPortraitRenderResource* m_pResource;   // +0x988
    void* m_pSceneResource; // +0x990, passed to slot 36 at client.dll:0x1f3192
    float m_vecShadowBoundsMin[3]; // +0x998 guess - two triples copied before applying shadow biases
    float m_vecShadowBoundsMax[3]; // +0x9a4
    float m_flShadowDepthBias;
    float m_flShadowSlopeScaleDepthBias;

    void RenderScene(void* pTarget, void* pSceneA, void* pSceneB, const CPortraitRenderParams* pParams, const CPortraitViewportRect* pRect); // src: client.dll:0x1f13a0

    virtual ~CDAC_PortraitWorldRenderer();
    void RenderToBounds(void* pSceneA, void* pSceneB, const CPortraitRenderParams* pParams, float flX0, float flY0, float flX1, float flY1);
};
static_assert(offsetof(CDAC_PortraitWorldRenderer, m_bParticleOnly) == 0x10, "particleonly");
static_assert(offsetof(CDAC_PortraitWorldRenderer, m_flShadowDepthBias) == 0x9b0, "shadowdepthbias");
static_assert(offsetof(CDAC_PortraitWorldRenderer, m_pRenderTarget) == 0x20, "CDAC_PortraitWorldRenderer::m_pRenderTarget");
static_assert(offsetof(CDAC_PortraitWorldRenderer, m_WorldState) == 0x30, "CDAC_PortraitWorldRenderer::m_WorldState");
static_assert(offsetof(CDAC_PortraitWorldRenderer, m_pResource) == 0x988, "CDAC_PortraitWorldRenderer::m_pResource");
static_assert(sizeof(CDAC_PortraitWorldRenderer) == 0x9c0, "CDAC_PortraitWorldRenderer size");
