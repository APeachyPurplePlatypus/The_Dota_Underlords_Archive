// src: RTTI (.?AVCSource2Client@@ & .?AVCViewEffects@@ in client.dll)
// Strings: "CSource2Client::Disconnect\n" (0xe7df18), "demo_start" (0xe7e2f0)
// Reconstructed Source 2 CSource2Client & CViewEffects straight-line virtual methods:
//   CSource2Client: HudVidInit (0x81b920, 30 B), UpdateAllEntityShadows (0x81dee0, 81 B),
//     PushActiveSession (0x834fb0, 90 B), OnDemoStart (0x81dda0, 94 B),
//     Disconnect (0x819750, 106 B), ReleaseResourceHandle (0x81fc40, 118 B).
//   CViewEffects: GetFadeParams (0x8a8f10, 109 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_vieweffects.h"
#include "../../include/source2/client_voice_status.h"

class IClientModeLight {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void OnShadowModeChanged(int nMode); // slot 11 (+0x58)
};
extern IClientModeLight* g_pClientModeLight; // src: client.dll:0x1162128

extern IGameEventManager2* g_pClientGameEventManager; // src: client.dll:0x118d6a0
extern IGameEventManager2* g_pLocalGameEventSink;     // src: client.dll:0x10b3050
extern void* g_DemoCallbackTable;                     // src: client.dll:0x1094220

struct CResourceObject {
    void* m_pVtable;
    void* m_pData;
    uint32_t m_nFlags;            // +0x10
    uint32_t m_nField14;          // +0x14
    volatile long m_nRefCount;    // +0x18 // volatile: atomic refcount decremented via _InterlockedDecrement
};
static_assert(offsetof(CResourceObject, m_nFlags) == 0x10, "CResourceObject::m_nFlags offset");
static_assert(offsetof(CResourceObject, m_nRefCount) == 0x18, "CResourceObject::m_nRefCount offset");

class IResourceSystemClient {
public:
    virtual void v0(); virtual void v1();
    virtual void DestroyResource(CResourceObject* pObj); // slot 2 (+0x10)
    virtual void v3();
    virtual void OnResourceReleaseFlagged(CResourceObject* pObj, int nReason, CResourceObject** ppObj); // slot 4 (+0x20)
};
extern IResourceSystemClient* g_pResourceSystemClient; // src: client.dll:0x111bc68

extern int LOG_CLIENT; // src: client.dll:0x115ac8c

// client.dll:0x81b920 (30 B)
int CSource2Client::HudVidInit() {
    g_VoiceStatus->VidInit(); // public Source SDK cdll_client_int.cpp CHLClient::HudVidInit
    return 1;
}

// client.dll:0x81dee0 (81 B)
void CSource2Client::UpdateAllEntityShadows() {
    g_pClientModeLight->OnShadowModeChanged(0);
    CClientEntityIterator iter(nullptr, nullptr);
    for (C_BaseEntity* pEnt = iter.Next(); pEnt != nullptr; pEnt = iter.Next()) {
        pEnt->OnShadowEffectChanged();
    }
}

// client.dll:0x834fb0 (90 B)
void CSource2Client::PushActiveSession(void* pTarget, void* pData) {
    {
        void* pSaved = pTarget;
        InitSessionTarget(pTarget, pData);
        PushActiveSessionScope(&pSaved, 1);
    }
    ++m_nActiveScopeDepth;
    NotifySessionActivated(pTarget, pData, 2);
}

// client.dll:0x81dda0 (94 B)
void CSource2Client::OnDemoStart(void* pArg, void** ppOut) {
    if (ppOut) {
        *ppOut = &g_DemoCallbackTable;
        OnDemoHook(pArg, ppOut);
        return;
    }
    IGameEvent* pEvent = g_pClientGameEventManager->CreateEvent("demo_start", false, nullptr);
    if (pEvent) {
        IGameEventManager2* pSink = reinterpret_cast<IGameEventManager2*>(&g_pLocalGameEventSink);
        pSink->FireEventClientSide(pEvent);
    }
}

// client.dll:0x819750 (106 B)
void CSource2Client::Disconnect() {
    if (LoggingSystem_IsChannelEnabled(LOG_CLIENT, LS_WARNING)) {
        LoggingSystem_Log(LOG_CLIENT, LS_WARNING, "CSource2Client::Disconnect\n");
    }
    DisconnectResetA();
    DisconnectResetB();
    DisconnectContext(m_pDisconnectCtx, m_nDisconnectId);
    while (m_nActiveScopeDepth > 0) {
        PopActiveSessionScope();
        --m_nActiveScopeDepth;
    }
    FinishDisconnect();
}

// client.dll:0x81fc40 (118 B)
void CSource2Client::ReleaseResourceHandle(void* pUnused, CResourceObject** ppObj, int32_t* pOutStatus) {
    (void)pUnused;
    CResourceObject* pObj = *ppObj;
    if (pObj && g_pResourceSystemClient) {
        if (pObj->m_nFlags & 0x20u) {
            g_pResourceSystemClient->OnResourceReleaseFlagged(pObj, 2, ppObj);
            pObj = *ppObj;
        }
        _InterlockedDecrement(&pObj->m_nRefCount);
        if (g_pResourceSystemClient && (*ppObj)->m_nRefCount == 0) {
            g_pResourceSystemClient->DestroyResource(*ppObj);
        }
    }
    *ppObj = nullptr;
    *pOutStatus = 0;
}

// client.dll:0x8a8f10 (109 B)
void CViewEffects::GetFadeParams(uint8_t* pR, uint8_t* pG, uint8_t* pB, uint8_t* pA, bool* pBlend) {
    FadeCalculate();
    *pR = static_cast<uint8_t>(m_FadeColorRGBA[0]);
    *pG = static_cast<uint8_t>(m_FadeColorRGBA[1]);
    *pB = static_cast<uint8_t>(m_FadeColorRGBA[2]);
    *pA = static_cast<uint8_t>(m_FadeColorRGBA[3]);
    *pBlend = m_bModulate;
}
