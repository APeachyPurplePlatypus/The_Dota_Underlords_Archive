// src: RTTI (.?AVC_Sprite@@), schema C_Sprite (work/include/source2/client_sprite.h)
// guess: C_Sprite_UpdateScaleAndBrightnessThink (client.dll:0x89dde0, 289 B; frozen C_Sprite in client_sprite.h)

#include "source2/client_sprite.h"

struct CSpriteThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CSpriteThinkList g_SpriteThinkList; // src: client.dll:0x10bda30
extern void Sprite_ClientThinkThunk();     // src: client.dll:0x08fbfc

static inline float ReadCurTimeFrom(CGlobalVarsClient* pVar)
{
    if (!pVar) {
        return 0.0f;
    }
    if (!pVar->m_bOverride && !pVar->m_bInitialized && pVar->m_pfnInit) {
        pVar->m_pfnInit(1);
    }
    return pVar->m_flCurTime;
}

// client.dll:0x89dde0 (289 B)
void C_Sprite_UpdateScaleAndBrightnessThink(C_Sprite* pSelf)
{
    bool bStopThink = true;
    if (pSelf->m_flSpriteScale != pSelf->m_flDestScale) {
        CGlobalVarsClient* pGlobals = g_pClientGlobalVars;
        pSelf->m_flStartScale = pSelf->m_flDestScale;
        pSelf->m_flDestScale = pSelf->m_flSpriteScale;
        pSelf->m_flScaleTimeStart = ReadCurTimeFrom(pGlobals);
        bStopThink = false;
    }
    if (pSelf->m_nBrightness != pSelf->m_nDestBrightness) {
        CGlobalVarsClient* pGlobals = g_pClientGlobalVars;
        pSelf->m_nStartBrightness = pSelf->m_nDestBrightness;
        pSelf->m_nDestBrightness = pSelf->m_nBrightness;
        pSelf->m_flBrightnessTimeStart = ReadCurTimeFrom(pGlobals);
        return;
    }
    if (bStopThink) {
        g_SpriteThinkList.SetNextClientThink(pSelf->GetEntityHandle(), 0, &Sprite_ClientThinkThunk, -1.0f);
    }
}
