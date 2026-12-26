#pragma once
// src: RTTI (.?AVCEnvCubemapFogSystem@@, .?AVCAutoGameSystem@@, .?AVCGameEventListener@@ in client.dll)
//      client.dll:0x272650
// Canonical Source 2 CEnvCubemapFogSystem header (reads client_flexscene.h & gameeventlistener.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "client_flexscene.h"
#include "gameeventlistener.h"

struct CCubemapFogResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle release (client.dll:0x2726be)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CCubemapFogResourceBinding, m_nFlags) == 0x10, "CCubemapFogResourceBinding::m_nFlags");
static_assert(offsetof(CCubemapFogResourceBinding, m_nRefCount) == 0x18, "CCubemapFogResourceBinding::m_nRefCount");

class ICubemapFogResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void OnResourceZeroRef(CCubemapFogResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void v03();
    virtual void NotifyResourceUnbind(CCubemapFogResourceBinding* pBinding, int32_t nReason, CCubemapFogResourceBinding** ppSlot); // slot 4 (+0x20)
};

extern ICubemapFogResourceSystem* g_pCubemapFogResourceSystem; // src: client.dll:0x111bc68

struct CCubemapFogStrongHandle {
    CCubemapFogResourceBinding* m_pBinding; // +0x00

    void Clear() {
        CCubemapFogResourceBinding* pBinding = m_pBinding;
        if (!pBinding) {
            return;
        }
        ICubemapFogResourceSystem* pSys = g_pCubemapFogResourceSystem;
        if (!pSys) {
            return;
        }
        if ((pBinding->m_nFlags & 0x20) != 0) {
            pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
            pBinding = m_pBinding;
        }
        _InterlockedDecrement(&pBinding->m_nRefCount);
        if (g_pCubemapFogResourceSystem) {
            if (m_pBinding->m_nRefCount == 0) {
                g_pCubemapFogResourceSystem->OnResourceZeroRef(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }
};
static_assert(sizeof(CCubemapFogStrongHandle) == 0x08, "CCubemapFogStrongHandle size");

class CEnvCubemapFogSystem : public CAutoGameSystem, public CGameEventListener {
public:
    uint8_t m_Opaque20[0x48];             // +0x20..+0x68 // RULE-EXCEPTION: filler-member, opaque cubemap fog state before cubemap handle (+0x68)
    CCubemapFogStrongHandle m_hCubemap;   // +0x68

    void Shutdown() override;             // src: client.dll:0x272650
};
static_assert(offsetof(CEnvCubemapFogSystem, m_hCubemap) == 0x68, "CEnvCubemapFogSystem::m_hCubemap");
