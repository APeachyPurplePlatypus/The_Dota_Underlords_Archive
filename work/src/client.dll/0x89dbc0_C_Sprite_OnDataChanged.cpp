// src: RTTI (.?AVC_Sprite@@ in client.dll, vtable slot 86 / +0x2b0);
//      schema C_Sprite (work/include/source2/client_sprite.h);
//      public Source SDK game/client/c_sprite.cpp C_Sprite::OnDataChanged.

#include <float.h>

#include "source2/client_sprite.h"
#include "source2/resource_name_info.h"
#include "source2/resource_strong_handle.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars); // src: imp:tier0.dll!_V_strncpy
extern void Sprite_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType);                       // src: client.dll:0x7ca2b0
extern void Sprite_ClientThinkThunk();                                                               // src: client.dll:0x08fbfc

struct CSpriteDataThinkList {
    void SetNextClientThink(CBaseHandle hEnt, CUtlStringToken nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};
extern CSpriteDataThinkList g_SpriteDataThinkList; // src: client.dll:0x10bda30

static inline uint32_t QuerySpriteEntityIndex(C_Sprite* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

// client.dll:0x89dbc0 (531 B)
void C_Sprite::OnDataChanged(DataUpdateType_t nUpdateType) {
    Sprite_BaseOnDataChanged(this, static_cast<int32_t>(nUpdateType));

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QuerySpriteEntityIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }

    if (nUpdateType == 0) {
        m_flDestScale = m_flSpriteScale;
        m_flStartScale = m_flSpriteScale;
        m_nDestBrightness = m_nBrightness;
        m_nStartBrightness = m_nBrightness;
    }

    OnShadowEffectChanged();

    if (m_hOldSpriteMaterial != m_hSpriteMaterial) {
        m_engineSprite.Shutdown();
        if (m_hSpriteMaterial) {
            const ResourceBindingBase_t* pBinding = static_cast<const ResourceBindingBase_t*>(m_hSpriteMaterial);
            char szName[260];
            if (pBinding->m_Name) {
                _V_strncpy(szName, pBinding->m_Name->m_ResourceNameSymbol.String(), sizeof(szName));
            } else {
                _V_strncpy(szName, "", sizeof(szName));
            }
            m_engineSprite.Init(szName);
        }
        OnModelIndexChanged(CWeakHandle<InfoForResourceTypeCModel>(), CWeakHandle<InfoForResourceTypeCModel>());
    }

    m_hOldSpriteMaterial = nullptr;

    CUtlStringToken hDefaultThink;
    hDefaultThink.m_nHashCode = 0;
    if (m_flSpriteScale == m_flDestScale && m_nBrightness == m_nDestBrightness) {
        g_SpriteDataThinkList.SetNextClientThink(GetEntityHandle(), hDefaultThink, &Sprite_ClientThinkThunk, -1.0f);
    } else {
        g_SpriteDataThinkList.SetNextClientThink(GetEntityHandle(), hDefaultThink, &Sprite_ClientThinkThunk, -1293.0f);
    }
}
