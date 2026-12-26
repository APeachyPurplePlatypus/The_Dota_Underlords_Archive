#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvScreenEffect sizeof 0x4e0 [2 fields])
//      RTTI (.?AVC_EnvScreenEffect@@ in client.dll:0x7f6400)
// Canonical Source 2 C_EnvScreenEffect header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CScreenEffectDelegate {
    void* m_pObj;
    void (*m_pfnCallback)();
};

class IScreenEffectManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void UnregisterEffect(int32_t nSlot, const CScreenEffectDelegate* pDel, void* pCtx); // slot 13 (+0x68)
};

extern IScreenEffectManager* g_pScreenEffectMgr; // src: client.dll:0x118f6e0
extern void* g_pScreenEffectCtx;                 // src: client.dll:0x118d868
extern void ScreenEffect_BaseUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0
extern void* ScreenEffect_GetDelegateTarget(C_BaseEntity* pEnt); // src: client.dll:0x074420
extern void ScreenEffect_OnCallback();                           // src: client.dll:0x7f6450

class C_EnvScreenEffect : public C_BaseEntity {
public:
    float m_flDuration; // +0x4d8
    int32_t m_nType;    // +0x4dc

    void UpdateOnRemove(); // src: client.dll:0x7f6400
};
static_assert(offsetof(C_EnvScreenEffect, m_flDuration) == 0x4d8, "C_EnvScreenEffect::m_flDuration");
static_assert(offsetof(C_EnvScreenEffect, m_nType) == 0x4dc, "C_EnvScreenEffect::m_nType");
static_assert(sizeof(C_EnvScreenEffect) == 0x4e0, "C_EnvScreenEffect size");
