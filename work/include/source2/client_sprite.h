#pragma once
// src: RTTI (.?AVC_Sprite@@, .?AVC_BaseModelEntity@@, .?AVC_SpriteRenderer@@ in client.dll)
//      schema (work/schemas/client.dll.json C_Sprite, sizeof 2072)
// Canonical Source 2 C_Sprite header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;

class C_SpriteRenderer {
public:
    virtual void v00();
    void* m_pRendererState0; // +0x08 (+0x6f0)
    void* m_pRendererState1; // +0x10 (+0x6f8)
};
static_assert(sizeof(C_SpriteRenderer) == 0x18, "C_SpriteRenderer size");

struct CSpriteEngineData {
    int32_t m_nReserved00;    // +0x00 (+0x770)
    int32_t m_nWidth;         // +0x04 (+0x774)
    int32_t m_nHeight;        // +0x08 (+0x778)
    uint8_t m_Opaque0C[0x94]; // +0x0c..+0xa0 // RULE-EXCEPTION: filler-member, opaque m_engineSprite tail (schema span 160 B)

    void Shutdown();                 // src: client.dll:0x89f540; guess: name
    void Init(const char* pszName);  // src: client.dll:0x89f040; guess: name
};
static_assert(sizeof(CSpriteEngineData) == 0xa0, "CSpriteEngineData size");

class C_Sprite : public C_BaseModelEntity, public C_SpriteRenderer {
public:
    C_Sprite(); // called by ops 2 and 4 of the schema class ops client.dll:0x29e4f0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    void* m_hSpriteMaterial;             // +0x700 (1792)
    CBaseHandle m_hAttachedToEntity;     // +0x708 (1800)
    int32_t m_nAttachment;               // +0x70c (1804)
    float m_flSpriteFramerate;           // +0x710 (1808)
    float m_flFrame;                     // +0x714 (1812)
    float m_flDieTime;                   // +0x718 (1816)
    uint32_t m_nAlign71C;                // +0x71c
    void* m_pSpriteSceneObject;          // +0x720 (schema m_flDieTime gap)
    int32_t m_nBrightness;               // +0x728 (1832)
    float m_flBrightnessDuration;        // +0x72c (1836)
    float m_flSpriteScale;               // +0x730 (1840)
    float m_flScaleDuration;             // +0x734 (1844)
    bool m_bWorldSpaceScale;             // +0x738 (1848)
    uint8_t m_nAlign739[3];              // +0x739..+0x73c
    float m_flGlowProxySize;             // +0x73c (1852)
    float m_flHDRColorScale;             // +0x740 (1856)
    float m_flLastTime;                  // +0x744 (1860)
    float m_flMaxFrame;                  // +0x748 (1864)
    float m_flStartScale;                // +0x74c (1868)
    float m_flDestScale;                 // +0x750 (1872)
    float m_flScaleTimeStart;            // +0x754 (1876)
    int32_t m_nStartBrightness;          // +0x758 (1880)
    int32_t m_nDestBrightness;           // +0x75c (1884)
    float m_flBrightnessTimeStart;       // +0x760 (1888)
    uint32_t m_nAlign764;                // +0x764
    void* m_hOldSpriteMaterial;          // +0x768 (1896)
    CSpriteEngineData m_engineSprite;    // +0x770..+0x810 (1904)
    int32_t m_nSpriteWidth;              // +0x810 (2064)
    int32_t m_nSpriteHeight;             // +0x814 (2068)

    void ComputeWorldSpaceSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) override; // slot 60: client.dll:0x89d280 (public SDK Sprite.cpp)
    void OnFirstReceived() override; // slot 35: client.dll:0x89cb30 (the body of the public SDK CSprite::Spawn)
    void TurnOn();                   // client.dll:0x89d760 (public SDK name)
    void SetScale(float flScale);    // src: client.dll:0x89d690 (public SDK name)
    // public SDK Sprite.h; both members are networked, a store is skipped when the value is already there
    void SetBrightness(int nBrightness, float flDuration = 0.0f) {
        if (m_nBrightness != nBrightness)
            m_nBrightness = nBrightness;
        if (m_flBrightnessDuration != flDuration)
            m_flBrightnessDuration = flDuration;
    }
    void AnimateThink(); // src: client.dll:0x89d550 (guess - advances m_flFrame and reschedules think)
    void OnDataChanged(DataUpdateType_t nUpdateType) override; // slot 86 (+0x2b0): client.dll:0x89dbc0 (public SDK C_Sprite::OnDataChanged)
};
static_assert(offsetof(C_Sprite, m_hSpriteMaterial) == 1792, "C_Sprite::m_hSpriteMaterial");
static_assert(offsetof(C_Sprite, m_flSpriteScale) == 1840, "C_Sprite::m_flSpriteScale");
static_assert(offsetof(C_Sprite, m_bWorldSpaceScale) == 1848, "C_Sprite::m_bWorldSpaceScale");
static_assert(offsetof(C_Sprite, m_engineSprite) == 1904, "C_Sprite::m_engineSprite");
static_assert(offsetof(C_Sprite, m_nSpriteWidth) == 2064, "C_Sprite::m_nSpriteWidth");
static_assert(sizeof(C_Sprite) == 2072, "C_Sprite size");
