// src: RTTI/ulrecon cls=CDACGameManager - CDACGameManager::Shutdown (host.dll:0x1c3160, 1363 B)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include <stddef.h>
#include <stdint.h>
#include "source2/resource_strong_handle.h"

struct CDACUnitVectorGroup {
    ~CDACUnitVectorGroup(); // src: host.dll:0x1bdf70
    uint64_t m_nField00[13];
};
static_assert(sizeof(CDACUnitVectorGroup) == 0x68, "CDACUnitVectorGroup size");

struct CGameEventListenerStub {
    uint64_t m_pData;
};
static_assert(sizeof(CGameEventListenerStub) == 0x08, "CGameEventListenerStub size");

class IGameManagerHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void RemoveListener(CGameEventListenerStub* pListener) = 0;
};

extern IGameManagerHost* g_pGameManagerHost;
extern void* g_pTier1Interface;
extern void DisconnectTier1Shutdown();

static inline void ClearStrongHandle(CStrongHandle<void>& handle) {
    if (handle.m_pBinding && g_pResourceHandleUtils) {
        if (handle.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                handle.m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)&handle);
        }
        --handle.m_pBinding->m_nRefCount;
        if (g_pResourceHandleUtils && handle.m_pBinding->m_nRefCount == 0) {
            g_pResourceHandleUtils->DeleteResource(handle.m_pBinding);
        }
        handle.m_pBinding = nullptr;
    }
}

class CDACGameManager {
public:
    uint64_t m_nField00[12];
    CGameEventListenerStub* m_pListener;
    CDACUnitVectorGroup* m_pVecGroup;
    CStrongHandle<void> m_hRes0;
    CStrongHandle<void> m_hRes1;
    CStrongHandle<void> m_hRes2;
    CStrongHandle<void> m_hRes3;
    CStrongHandle<void> m_hRes4;
    CStrongHandle<void> m_hRes5;
    CStrongHandle<void> m_hRes6;
    CStrongHandle<void> m_hRes7;
    CStrongHandle<void> m_hRes8;
    CStrongHandle<void> m_hRes9;
    CStrongHandle<void> m_hRes10;
    CStrongHandle<void> m_hRes11;
    CStrongHandle<void> m_hRes12;

    void Shutdown();
};
static_assert(offsetof(CDACGameManager, m_pListener) == 0x60, "m_pListener");
static_assert(offsetof(CDACGameManager, m_pVecGroup) == 0x68, "m_pVecGroup");
static_assert(offsetof(CDACGameManager, m_hRes0) == 0x70, "m_hRes0");
static_assert(offsetof(CDACGameManager, m_hRes12) == 0xd0, "m_hRes12");

void CDACGameManager::Shutdown() {
    delete m_pVecGroup;
    m_pVecGroup = nullptr;
    ClearStrongHandle(m_hRes0);
    ClearStrongHandle(m_hRes1);
    ClearStrongHandle(m_hRes2);
    ClearStrongHandle(m_hRes3);
    ClearStrongHandle(m_hRes4);
    ClearStrongHandle(m_hRes5);
    ClearStrongHandle(m_hRes6);
    ClearStrongHandle(m_hRes7);
    ClearStrongHandle(m_hRes8);
    ClearStrongHandle(m_hRes9);
    ClearStrongHandle(m_hRes10);
    ClearStrongHandle(m_hRes11);
    ClearStrongHandle(m_hRes12);
    g_pGameManagerHost->RemoveListener(m_pListener);
    delete m_pListener;
    m_pListener = nullptr;
    if (g_pTier1Interface) {
        DisconnectTier1Shutdown();
    }
}
