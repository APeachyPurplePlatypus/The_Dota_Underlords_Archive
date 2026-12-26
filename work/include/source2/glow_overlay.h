#pragma once
// src: RTTI .?AVCGlowOverlay@@ (client.dll vtable 0xe8bd00); public Source SDK 2013 game/client/glow_overlay.h (names, order)

#include <stddef.h>
#include <stdint.h>

#include "client_viewrender.h"
#include "mathlib_types.h"

// src: public Source SDK glow_overlay.h; 0x20 bytes (client.dll:0x8628d1 shl rax, 5)
class CGlowSprite {
public:
    Vector m_vColor;               // +0x00
    float m_flHorzSize;            // +0x0c
    float m_flVertSize;            // +0x10
    CVrStrongHandle m_hMaterial;   // +0x18 guess: name (SDK m_pMaterial)
};
static_assert(sizeof(CGlowSprite) == 0x20, "CGlowSprite size");

typedef uint64_t pixelvis_handle_t; // guess: width (public Source SDK pixelvis name)

class CGlowOverlay {
public:
    enum { MAX_SPRITES = 4 };

    virtual ~CGlowOverlay();                                                                   // slot 0: client.dll:0x861fa0
    virtual bool Update();                                                                     // slot 1: client.dll:0x8620f0 guess: name
    virtual void v02();                                                                        // slot 2: client.dll:0x74430
    virtual void CalcSpriteColorAndSize(float flDot, CGlowSprite* pSprite, float* flHorzSize, float* flVertSize, Vector* vColor); // slot 3: 0x862490
    virtual void CalcBasis(const Vector& vToGlow, float flHorzSize, float flVertSize, Vector& vBasePt, Vector& vUp, Vector& vRight); // slot 4: 0x862600
    virtual void Draw(bool bCacheFullSceneState);                                              // slot 5: 0x862790

    void UpdateGlowObstruction(const Vector& vToGlow, bool bCacheFullSceneState);              // client.dll:0x8622a0
    float CalcGlowAspect();

    Vector m_vPos;                       // +0x08
    bool m_bDirectional;                 // +0x14
    Vector m_vDirection;                 // +0x18
    bool m_bInSky;                       // +0x24
    float m_skyObstructionScale;         // +0x28
    CGlowSprite m_Sprites[MAX_SPRITES];  // +0x30
    int m_nSprites;                      // +0xb0
    float m_flProxyRadius;               // +0xb4
    float m_flHDRColorScale;             // +0xb8
    float m_flGlowObstructionScale;      // +0xbc
    bool m_bCacheGlowObstruction;        // +0xc0
    bool m_bCacheSkyObstruction;         // +0xc1 guess: SDK name by position
    bool m_bActivated;                   // +0xc2 guess: SDK name by position
    pixelvis_handle_t m_queryHandle;     // +0xc8
};
static_assert(offsetof(CGlowOverlay, m_Sprites) == 0x30, "CGlowOverlay::m_Sprites");
static_assert(offsetof(CGlowOverlay, m_nSprites) == 0xb0, "CGlowOverlay::m_nSprites");
static_assert(offsetof(CGlowOverlay, m_flGlowObstructionScale) == 0xbc, "CGlowOverlay::m_flGlowObstructionScale");
static_assert(offsetof(CGlowOverlay, m_queryHandle) == 0xc8, "CGlowOverlay::m_queryHandle");

// src: public Source SDK mathlib.h
inline float fsel(float fComparand, float fValGE, float fLT) { return fComparand >= 0 ? fValGE : fLT; }
inline float RemapValClamped(float val, float A, float B, float C, float D) {
    if (A == B)
        return fsel(val - B, D, C);
    float cVal = (val - A) / (B - A);
    cVal = cVal < 0.0f ? 0.0f : (cVal > 1.0f ? 1.0f : cVal);

    return C + (D - C) * cVal;
}
