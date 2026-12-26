// src: RTTI (.?AVC_PointWorldText@@ in client.dll, vtable 0xe8eff8;
//      .?AVC_Sprite@@, vtable 0xe9cdc8; .?AVC_SpriteRenderer@@, vtable 0xe9d500;
//      str "Warning! Can't specify mins/maxs for point entities! (%s)\n" @ 0xd60708)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_PointWorldText (3 RVAs) & C_Sprite (2 RVAs) straight-line virtual methods (5 RVAs):
//   C_PointWorldText: OnPreSpawn (0x262e50, 192 B), OnDataChanged (0x87b8e0, 213 B),
//     OnPostDataChanged (0x87b9c0, 108 B).
//   C_Sprite: OnPostDataChanged (0x89c6f0, 82 B), GetRenderBounds (0x89d990, 139 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "../../include/source2/client_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CRenderCallbackDelegate {
    void* m_pObject;
    void* m_pfnCallback;
};
static_assert(sizeof(CRenderCallbackDelegate) == 0x10, "CRenderCallbackDelegate size");

struct CWorldTextHelpers {
    static uint32_t ComputeFontHash(const char* pszFontName, float flFontSize);               // src: client.dll:0x87b130
    static void* GetEntitySelf(C_BaseEntity* pEnt);                                           // src: client.dll:0x074420
    static void* RegisterRenderCallback(CRenderComponent* pComp, CRenderCallbackDelegate* pDel, int nFlags); // src: client.dll:0x2527e0
    static bool KVHasKey(CEntityKeyValues* pKV, uint32_t nHash);                              // src: client.dll:0xa62440
    static void KVRemoveKey(CEntityKeyValues* pKV, uint32_t nHash);                           // src: client.dll:0xa62a70
    static void EntityInstancePreSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV);         // src: client.dll:0xa69540
    static void BaseEntityOnDataChanged(C_BaseEntity* pEnt);                                  // src: client.dll:0x7ca2b0
    static void WorldTextRenderCallback();                                                    // src: client.dll:0x87d1c0
    static void SpriteRenderCallback();                                                       // src: client.dll:0x89e8b0
};

struct CSceneObjectHandle {
    void* m_pSceneObject;
};
static_assert(sizeof(CSceneObjectHandle) == 0x08, "CSceneObjectHandle size");

static inline uint32_t QueryEntityIndexVal(C_BaseEntity* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

class C_ModelPointEntity : public C_BaseModelEntity {};
static_assert(sizeof(C_ModelPointEntity) == 0x6e8, "C_ModelPointEntity size");

// Schema: work/schemas/client.dll.json C_PointWorldText (sizeof 0x960 = 2400 B)
class C_PointWorldText : public C_ModelPointEntity {
public:
    void OnPreSpawn(CEntityKeyValues* pKV);
    void OnDataChanged();
    void OnPostDataChanged();

    void* m_pRenderCallback;            // +0x06e8
    bool m_bForceRecreateNextUpdate;    // +0x06f0
    uint8_t m_nAlign6F1;                // +0x06f1
    uint16_t m_nAlign6F2;               // +0x06f2
    uint32_t m_nFontHash;               // +0x06f4
    CSceneObjectHandle m_hSceneObject;  // +0x06f8
    char m_messageText[512];            // +0x0700
    char m_FontName[64];                // +0x0900
    bool m_bEnabled;                    // +0x0940
    bool m_bFullbright;                 // +0x0941
    uint16_t m_nAlign942;               // +0x0942
    float m_flWorldUnitsPerPx;          // +0x0944
    float m_flFontSize;                 // +0x0948
    float m_flDepthOffset;              // +0x094c
    uint32_t m_Color;                   // +0x0950
    int32_t m_nJustifyHorizontal;       // +0x0954
    int32_t m_nJustifyVertical;         // +0x0958
    int32_t m_nReorientMode;            // +0x095c
};
static_assert(offsetof(C_PointWorldText, m_bForceRecreateNextUpdate) == 0x6f0, "C_PointWorldText::m_bForceRecreateNextUpdate offset");
static_assert(offsetof(C_PointWorldText, m_hSceneObject) == 0x6f8, "C_PointWorldText::m_hSceneObject offset");
static_assert(offsetof(C_PointWorldText, m_FontName) == 0x900, "C_PointWorldText::m_FontName offset");
static_assert(offsetof(C_PointWorldText, m_flFontSize) == 0x948, "C_PointWorldText::m_flFontSize offset");
static_assert(sizeof(C_PointWorldText) == 0x960, "C_PointWorldText size");

// client.dll:0x262e50 (192 B)
void C_PointWorldText::OnPreSpawn(CEntityKeyValues* pKV) {
    if (CWorldTextHelpers::KVHasKey(pKV, 0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        CWorldTextHelpers::KVRemoveKey(pKV, 0xb20e433du);
    }
    if (CWorldTextHelpers::KVHasKey(pKV, 0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        CWorldTextHelpers::KVRemoveKey(pKV, 0x158de25fu);
    }
    CWorldTextHelpers::EntityInstancePreSpawn(this, pKV);
    Spawn(pKV);
}

// client.dll:0x87b8e0 (213 B)
void C_PointWorldText::OnDataChanged() {
    CWorldTextHelpers::BaseEntityOnDataChanged(this);
    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX), static_cast<uint8_t>(m_nRenderMode), FLT_MAX, 0.0f);
    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryEntityIndexVal(this));
    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);
    if (-1.0f < m_flShadowStrength) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }
    m_bForceRecreateNextUpdate = true;
    m_nFontHash = CWorldTextHelpers::ComputeFontHash(m_FontName, m_flFontSize);
}

// client.dll:0x87b9c0 (108 B)
void C_PointWorldText::OnPostDataChanged() {
    BaseModelOnPostData();
    m_nFontHash = CWorldTextHelpers::ComputeFontHash(m_FontName, m_flFontSize);
    if (m_CRenderComponent) {
        CRenderCallbackDelegate del;
        del.m_pfnCallback = reinterpret_cast<void*>(&CWorldTextHelpers::WorldTextRenderCallback);
        del.m_pObject = CWorldTextHelpers::GetEntitySelf(this);
        m_pRenderCallback = CWorldTextHelpers::RegisterRenderCallback(m_CRenderComponent, &del, 0);
    }
}

class C_SpriteRenderer {
public:
    virtual void v0();
    void* m_pRendererState0; // +0x08
    void* m_pRendererState1; // +0x10
};
static_assert(sizeof(C_SpriteRenderer) == 0x18, "C_SpriteRenderer size");

// Schema: work/schemas/client.dll.json C_Sprite (sizeof 0x818 = 2072 B)
class C_Sprite : public C_BaseModelEntity, public C_SpriteRenderer {
public:
    virtual float GetSpriteScale(); // slot 212 (+0x6a0), src: client.dll:0x89d870

    void OnPostDataChanged();
    void GetRenderBounds(Vector& mins, Vector& maxs);

    uint64_t m_hSpriteMaterial;         // +0x0700
    CBaseHandle m_hAttachedToEntity;    // +0x0708
    int32_t m_nAttachment;              // +0x070c
    float m_flSpriteFramerate;          // +0x0710
    float m_flFrame;                    // +0x0714
    float m_flDieTime;                  // +0x0718
    int32_t m_nAlign71C;                // +0x071c
    void* m_pRenderCallback;            // +0x0720
    int32_t m_nBrightness;              // +0x0728
    float m_flBrightnessDuration;       // +0x072c
    float m_flSpriteScale;              // +0x0730
    float m_flScaleDuration;            // +0x0734
    bool m_bWorldSpaceScale;            // +0x0738
    uint8_t m_nAlign739;                // +0x0739
    uint16_t m_nAlign73A;               // +0x073a
    float m_flGlowProxySize;            // +0x073c
    float m_flHDRColorScale;            // +0x0740
    float m_flLastTime;                 // +0x0744
    float m_flMaxFrame;                 // +0x0748
    float m_flStartScale;               // +0x074c
    float m_flDestScale;                // +0x0750
    float m_flScaleTimeStart;           // +0x0754
    int32_t m_nStartBrightness;         // +0x0758
    int32_t m_nDestBrightness;          // +0x075c
    float m_flBrightnessTimeStart;      // +0x0760
    int32_t m_nAlign764;                // +0x0764
    uint64_t m_hOldSpriteMaterial;      // +0x0768
    uint8_t m_engineSprite[160];        // +0x0770 (schema span 160 B)
    int32_t m_nSpriteWidth;             // +0x0810
    int32_t m_nSpriteHeight;            // +0x0814
};
static_assert(offsetof(C_Sprite, m_hSpriteMaterial) == 0x700, "C_Sprite::m_hSpriteMaterial offset");
static_assert(offsetof(C_Sprite, m_pRenderCallback) == 0x720, "C_Sprite::m_pRenderCallback offset");
static_assert(offsetof(C_Sprite, m_bWorldSpaceScale) == 0x738, "C_Sprite::m_bWorldSpaceScale offset");
static_assert(offsetof(C_Sprite, m_nSpriteWidth) == 0x810, "C_Sprite::m_nSpriteWidth offset");
static_assert(sizeof(C_Sprite) == 0x818, "C_Sprite size");

// client.dll:0x89c6f0 (82 B)
void C_Sprite::OnPostDataChanged() {
    BaseModelOnPostData();
    if (m_CRenderComponent) {
        CRenderCallbackDelegate del;
        del.m_pfnCallback = reinterpret_cast<void*>(&CWorldTextHelpers::SpriteRenderCallback);
        del.m_pObject = CWorldTextHelpers::GetEntitySelf(this);
        m_pRenderCallback = CWorldTextHelpers::RegisterRenderCallback(m_CRenderComponent, &del, 0);
    }
}

// client.dll:0x89d990 (139 B)
void C_Sprite::GetRenderBounds(Vector& mins, Vector& maxs) {
    float flRadius = GetSpriteScale() * 0.5f;
    if (!m_bWorldSpaceScale) {
        int32_t nMaxDim = (m_nSpriteWidth > m_nSpriteHeight) ? m_nSpriteWidth : m_nSpriteHeight;
        flRadius *= static_cast<float>(nMaxDim);
    }
    mins.x = -flRadius;
    mins.y = -flRadius;
    mins.z = -flRadius;
    maxs.x = flRadius;
    maxs.y = flRadius;
    maxs.z = flRadius;
}
