// src: RTTI .?AVCFlashlightEffect@@; public Source SDK (Alien Swarm) game/client/flashlighteffect.h/.cpp;
//      disasm client.dll:0x7d8210, 0x847f80, 0x5ca9d0; imp:tier0.dll!g_pMemAlloc.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_countdown_timer.h"
#include "source2/mathlib_vecmat.h"
#include "source2/tier0_memalloc.h"

struct FlashlightState_t {
    Vector m_vecLightOrigin;           // +0x000
    float m_quatOrientation[4];        // +0x00c
    float m_NearZ;                     // +0x01c
    float m_FarZ;                      // +0x020
    float m_fHorizontalFOVDegrees;     // +0x024
    float m_fVerticalFOVDegrees;       // +0x028
    bool m_bOrtho;                     // +0x02c
    float m_fOrthoLeft;                // +0x030
    float m_fOrthoRight;               // +0x034
    float m_fOrthoTop;                 // +0x038
    float m_fOrthoBottom;              // +0x03c
    float m_fQuadraticAtten;           // +0x040
    float m_fLinearAtten;              // +0x044
    float m_fConstantAtten;            // +0x048
    float m_FarZAtten;                 // +0x04c
    float m_Color[4];                  // +0x050
    float m_fShadowSlopeScaleDepthBias;// +0x060
    float m_fShadowDepthBias;          // +0x064
    float m_fShadowFilterSize;         // +0x068
    float m_flShadowJitterSeed;        // +0x06c
    int32_t m_nSpotlightTextureFrame;  // +0x070
    float m_flProjectionSize;          // +0x074
    float m_flProjectionRotation;      // +0x078
    bool m_bEnableShadows;             // +0x07c
    bool m_bDrawShadowFrustum;         // +0x07d
    bool m_bUberlight;                 // +0x07e
    bool m_bVolumetric;                // +0x07f
    float m_flUberlightNearEdge;       // +0x080
    float m_flUberlightFarEdge;        // +0x084
    float m_flUberlightCutOn;          // +0x088
    float m_flUberlightFallOff;        // +0x08c
    void* m_hSpotlightTexture;         // +0x090
    void* m_hCookieTexture;            // +0x098
    float m_matWorldToShadow[4][4];    // +0x0a0..+0x0e0 (wait: check +0xd0 int & +0xd8 memset 0xa0)
    float m_flUberlightParams[40];     // +0x0e0..+0x180
    float m_matProjection[4][4];       // +0x180..+0x1c0
    float m_matView[4][4];             // +0x1c0..+0x200
    float m_matInvViewProj[4][4];      // +0x200..+0x240
    float m_vecFrustumCorners[4];      // +0x240..+0x250
};
static_assert(sizeof(FlashlightState_t) == 0x250, "FlashlightState_t size");

class CFlashlightEffect {
public:
    CFlashlightEffect(int nEntIndex = 0, const char* pszTextureName = nullptr, float flFov = 0.0f, float flFarZ = 0.0f, float flLinearAtten = 0.0f); // src: client.dll:0x847f80
    virtual void UpdateLight(const Vector& vecPos, const Vector& vecDir, const Vector& vecRight, const Vector& vecUp, int nDistance);
    virtual ~CFlashlightEffect();

    void TurnOn() {
        m_bIsOn = true;
        m_flCurrentPullBackDist = 1.0f;
    }

    bool m_bIsOn;                      // +0x008
    int m_nEntIndex;                   // +0x00c
    uint64_t m_FlashlightHandle;       // +0x010
    bool m_bMuzzleFlashEnabled;        // +0x018
    float m_flMuzzleFlashBrightness;   // +0x01c
    Vector m_vecLastOrigin;            // +0x020
    Vector m_vecLastForward;           // +0x02c
    float m_flDistMod;                 // +0x038
    float m_flDistModVel;              // +0x03c
    float m_flFov;                     // +0x040
    float m_flFarZ;                    // +0x044
    float m_flLinearAtten;             // +0x048
    bool m_bCastsShadows;              // +0x04c
    float m_flCurrentPullBackDist;     // +0x050
    void* m_pFlashlightTexture;        // +0x058
    void* m_pMuzzleFlashTexture;       // +0x060
    void* m_pUberlightTexture;         // +0x068
    char m_textureName[64];            // +0x070
    FlashlightState_t m_flashlightState; // +0x0b0
    void* m_pLightObject;              // +0x300
};
static_assert(offsetof(CFlashlightEffect, m_bIsOn) == 0x08, "CFlashlightEffect::m_bIsOn");
static_assert(offsetof(CFlashlightEffect, m_flCurrentPullBackDist) == 0x50, "CFlashlightEffect::m_flCurrentPullBackDist");
static_assert(sizeof(CFlashlightEffect) == 0x308, "CFlashlightEffect size");

class CFlashlightEffectManager {
public:
    void TurnOnFlashlight(int nEntIndex, const char* pszTextureName, float flFov, float flFarZ, float flLinearAtten);

private:
    CFlashlightEffect* m_pFlashlightEffect; // +0x00
    const char* m_pFlashlightTextureName;   // +0x08
    int m_nFlashlightEntIndex;              // +0x10
    float m_flFov;                          // +0x14
    float m_flFarZ;                         // +0x18
    float m_flLinearAtten;                  // +0x1c
    int m_nMuzzleFlashFrameCountdown;       // +0x20
    CountdownTimer m_muzzleFlashTimer;      // +0x28
    float m_flMuzzleFlashBrightness;        // +0x38
    float m_flReserved3c;                   // +0x3c
    bool m_bFlashlightOn;                   // +0x40
    int m_nFXComputeFrame;                  // +0x44
    bool m_bFlashlightOnOverride;           // +0x48
};
static_assert(sizeof(CFlashlightEffectManager) == 0x50, "CFlashlightEffectManager size");

// client.dll:0x7d8210 (246 B)
void CFlashlightEffectManager::TurnOnFlashlight(int nEntIndex, const char* pszTextureName, float flFov, float flFarZ, float flLinearAtten) {
    m_pFlashlightTextureName = pszTextureName;
    m_nFlashlightEntIndex = nEntIndex;
    m_flFov = flFov;
    m_flFarZ = flFarZ;
    m_flLinearAtten = flLinearAtten;
    m_bFlashlightOn = true;

    if (m_bFlashlightOnOverride)
        return;

    if (!m_pFlashlightEffect) {
        if (pszTextureName) {
            m_pFlashlightEffect = new CFlashlightEffect(m_nFlashlightEntIndex, pszTextureName, flFov, flFarZ, flLinearAtten);
        } else {
            m_pFlashlightEffect = new CFlashlightEffect(m_nFlashlightEntIndex);
        }
    }

    if (m_pFlashlightEffect) {
        m_pFlashlightEffect->TurnOn();
    }
}
