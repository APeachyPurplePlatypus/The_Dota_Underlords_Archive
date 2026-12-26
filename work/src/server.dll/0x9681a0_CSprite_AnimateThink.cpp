// src: RTTI (.?AVCSprite@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSprite 0x6a8, base CBaseModelEntity 0x638);
//      public Source SDK game/shared/Sprite.cpp CSprite::AnimateThink / Animate / TurnOff.

#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

static int32_t s_nSpriteUpdateTransmitDepth; // src: server.dll:0x1298bdc

class CSprite : public CBaseModelEntity {
public:
    typedef CSprite ThisClass;

    void AnimateThink(); // src: server.dll:0x9681a0
    void TurnOff();      // src: server.dll:0x968840

    void* m_hSpriteMaterial;          // +0x638
    CBaseHandle m_hAttachedToEntity;  // +0x640
    int32_t m_nAttachment;            // +0x644
    float m_flSpriteFramerate;        // +0x648
    CNetworkVar(float, m_flFrame);    // +0x64c
    float m_flDieTime;                // +0x650 (schema span 16 B through +0x660)
    alignas(16) uint32_t m_nBrightness; // +0x660
    float m_flBrightnessDuration;     // +0x664
    float m_flSpriteScale;            // +0x668
    float m_flScaleDuration;          // +0x66c
    bool m_bWorldSpaceScale;          // +0x670
    float m_flGlowProxySize;          // +0x674
    float m_flHDRColorScale;          // +0x678
    float m_flLastTime;               // +0x67c
    float m_flMaxFrame;               // +0x680
    float m_flStartScale;             // +0x684
    float m_flDestScale;              // +0x688
    float m_flScaleTimeStart;         // +0x68c
    int32_t m_nStartBrightness;       // +0x690
    int32_t m_nDestBrightness;        // +0x694
    float m_flBrightnessTimeStart;    // +0x698
    int32_t m_nSpriteWidth;           // +0x69c
    int32_t m_nSpriteHeight;          // +0x6a0
};
static_assert(offsetof(CSprite, m_flSpriteFramerate) == 0x648, "CSprite::m_flSpriteFramerate");
static_assert(offsetof(CSprite, m_flFrame) == 0x64c, "CSprite::m_flFrame");
static_assert(offsetof(CSprite, m_flLastTime) == 0x67c, "CSprite::m_flLastTime");
static_assert(offsetof(CSprite, m_flMaxFrame) == 0x680, "CSprite::m_flMaxFrame");

static constexpr uint32_t SF_SPRITE_ONCE = 0x0002;
static constexpr uint32_t EF_NODRAW = 0x0020;

static inline float GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

void CSprite::AnimateThink() {
    float flCurTime = GetCurTime();
    m_flFrame = (flCurTime - m_flLastTime) * m_flSpriteFramerate + m_flFrame;
    if (m_flFrame > m_flMaxFrame) {
        if (m_spawnflags & SF_SPRITE_ONCE) {
            SetEffects(static_cast<int>(m_fEffects | EF_NODRAW));
            if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
                ++s_nSpriteUpdateTransmitDepth;
                UpdateTransmitState();
                --s_nSpriteUpdateTransmitDepth;
            }
            SetNextThink(-1.0f, nullptr);
        } else if (m_flMaxFrame > 0.0f) {
            m_flFrame = fmodf(m_flFrame, m_flMaxFrame);
        }
    }
    SetNextThink(GetCurTime(), nullptr);
    m_flLastTime = GetCurTime();
}
