#pragma once
// src: RTTI (.?AVCUI_CanvasRenderer@@ in client.dll:0x93a7f0)
// Canonical Source 2 CUI_CanvasRenderer header (standalone, 0 overlap with frozen headers).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct CCanvasResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle dtor (client.dll:0x93a88b)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CCanvasResourceBinding, m_nFlags) == 0x10, "CCanvasResourceBinding::m_nFlags");
static_assert(offsetof(CCanvasResourceBinding, m_nRefCount) == 0x18, "CCanvasResourceBinding::m_nRefCount");

class ICanvasResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void OnResourceZeroRef(CCanvasResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void v03();
    virtual void NotifyResourceUnbind(CCanvasResourceBinding* pBinding, int32_t nReason, CCanvasResourceBinding** ppSlot); // slot 4 (+0x20)
};

extern ICanvasResourceSystem* g_pCanvasResourceSystem; // src: client.dll:0x111bc68

struct CCanvasStrongHandle {
    CCanvasResourceBinding* m_pBinding; // +0x00

    ~CCanvasStrongHandle() {
        CCanvasResourceBinding* pBinding = m_pBinding;
        if (!pBinding) {
            return;
        }
        ICanvasResourceSystem* pSys = g_pCanvasResourceSystem;
        if (!pSys) {
            return;
        }
        if ((pBinding->m_nFlags & 0x20) != 0) {
            pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
            pBinding = m_pBinding;
        }
        _InterlockedDecrement(&pBinding->m_nRefCount);
        if (g_pCanvasResourceSystem) {
            if (m_pBinding->m_nRefCount == 0) {
                g_pCanvasResourceSystem->OnResourceZeroRef(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }
};
static_assert(sizeof(CCanvasStrongHandle) == 0x08, "CCanvasStrongHandle size");

class ICanvasDrawCommand {
public:
    virtual ~ICanvasDrawCommand(); // slot 0 (+0x00)
    ICanvasDrawCommand* m_pNext;   // +0x08
};
static_assert(offsetof(ICanvasDrawCommand, m_pNext) == 0x08, "ICanvasDrawCommand::m_pNext");

class CUI_CanvasRenderer {
public:
    uint64_t m_nReserved08;           // +0x08
    CCanvasStrongHandle m_hMaterial;  // +0x10
    uint8_t m_Opaque18[0x10];         // +0x18..+0x28 // RULE-EXCEPTION: filler-member, opaque canvas renderer fields before command list (+0x28)
    ICanvasDrawCommand* m_pCmdHead;   // +0x28
    ICanvasDrawCommand** m_ppCmdTail; // +0x30

    virtual ~CUI_CanvasRenderer(); // src: client.dll:0x93a7f0
};
static_assert(offsetof(CUI_CanvasRenderer, m_hMaterial) == 0x10, "CUI_CanvasRenderer::m_hMaterial");
static_assert(offsetof(CUI_CanvasRenderer, m_pCmdHead) == 0x28, "CUI_CanvasRenderer::m_pCmdHead");
static_assert(offsetof(CUI_CanvasRenderer, m_ppCmdTail) == 0x30, "CUI_CanvasRenderer::m_ppCmdTail");
static_assert(sizeof(CUI_CanvasRenderer) == 0x38, "CUI_CanvasRenderer size");
