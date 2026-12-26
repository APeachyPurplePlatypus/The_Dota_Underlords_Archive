#pragma once
// Own copy of work/include/source2/server_sprite.h with the effect-toggle and think methods added (shared header is frozen).
// src: RTTI (.?AVCSprite@@, .?AVCSpriteOriented@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSprite 0x6a8 [23 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSprite header.

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

extern void* g_pEntitySystemRemove; // src: server.dll:0x12538a0
extern void FUN_00b2b7e0(void* pSystem, CBaseEntity* pEnt); // src: server.dll:0xb2b7e0


// ---- CSprite (schema server.dll.json: sizeof 0x6a8, 23 fields, base CBaseModelEntity) ----
class CSprite : public CBaseModelEntity {
public:
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) override; // server.dll:0x9687a0 (153 B)

    void GetWorldSpaceBounds(Vector* pMins, Vector* pMaxs);                                     // server.dll:0x967a40 (282 B)
    void TurnOff();                                                                             // server.dll:0x968840 (91 B)
    void Toggle();                                                                              // server.dll:0x9688b0 (110 B)
    void FUN_00968380();                                                                        // server.dll:0x968380 (192 B)
    void FUN_009681a0();                                                                        // src: server.dll:0x9681a0
    void TurnOn();                                                                              // src: server.dll:0x968640
    bool IsEffectActive(uint32_t nEffects) const { return (m_fEffects & nEffects) != 0; }

    void* m_hSpriteMaterial;        // +0x638
    CBaseHandle m_hAttachedToEntity;// +0x640
    int32_t m_nAttachment;          // +0x644
    float m_flSpriteFramerate;      // +0x648
    float m_flFrame;                // +0x64c
    float m_flDieTime;              // +0x650
    uint32_t m_nReserved654;        // +0x654
    uint64_t m_nReserved658;        // +0x658
    uint32_t m_nBrightness;         // +0x660
    float m_flBrightnessDuration;   // +0x664
    float m_flSpriteScale;          // +0x668
    float m_flScaleDuration;        // +0x66c
    bool m_bWorldSpaceScale;        // +0x670
    float m_flGlowProxySize;        // +0x674
    float m_flHDRColorScale;        // +0x678
    float m_flLastTime;             // +0x67c
    float m_flMaxFrame;             // +0x680
    float m_flStartScale;           // +0x684
    float m_flDestScale;            // +0x688
    float m_flScaleTimeStart;       // +0x68c
    int32_t m_nStartBrightness;     // +0x690
    int32_t m_nDestBrightness;      // +0x694
    float m_flBrightnessTimeStart;  // +0x698
    int32_t m_nSpriteWidth;         // +0x69c
    int32_t m_nSpriteHeight;        // +0x6a0
    uint32_t m_nReserved6a4;        // +0x6a4
};
static_assert(offsetof(CSprite, m_hSpriteMaterial) == 0x638, "CSprite::m_hSpriteMaterial");
static_assert(offsetof(CSprite, m_flSpriteScale) == 0x668, "CSprite::m_flSpriteScale");
static_assert(offsetof(CSprite, m_bWorldSpaceScale) == 0x670, "CSprite::m_bWorldSpaceScale");
static_assert(offsetof(CSprite, m_nSpriteWidth) == 0x69c, "CSprite::m_nSpriteWidth");
static_assert(offsetof(CSprite, m_nSpriteHeight) == 0x6a0, "CSprite::m_nSpriteHeight");
static_assert(sizeof(CSprite) == 0x6a8, "CSprite size");
