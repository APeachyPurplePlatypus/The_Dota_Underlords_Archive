#pragma once
// src: RTTI (.?AVCVScriptGameEventListener@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x40d600 & client.dll:0x2cc9d0 (167 B, 43 insns, 2-DLL twin).
// Canonical Source 2 CVScriptGameEventListener header (reuses read-only gameeventlistener.h).

#include "source2/gameeventlistener.h"

struct CVScriptEventTreeMem {
    void* m_pMemory;        // +0x00 (obj +0x18)
    int32_t m_nAllocCount;  // +0x08 (obj +0x20)
    int32_t m_nGrowSize;    // +0x0c (obj +0x24)

    ~CVScriptEventTreeMem() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};
static_assert(sizeof(CVScriptEventTreeMem) == 0x10, "CVScriptEventTreeMem size");

struct CVScriptEventTree {
    void* m_LessFunc;              // +0x00 (obj +0x10)
    CVScriptEventTreeMem m_Mem;    // +0x08 (obj +0x18)
    uint8_t m_OpaqueTail[0x28];    // +0x18..+0x40 // RULE-EXCEPTION: filler-member, opaque RBTree links/root state (+0x18..+0x40)

    void RemoveAll();              // src: server.dll:0x09a860
    ~CVScriptEventTree() {
        RemoveAll();
    }
};
static_assert(sizeof(CVScriptEventTree) == 0x40, "CVScriptEventTree size");

class CVScriptGameEventListener : public CGameEventListener {
public:
    CVScriptEventTree m_Listeners; // +0x10..+0x50

    CVScriptGameEventListener();
};
static_assert(offsetof(CVScriptGameEventListener, m_Listeners) == 0x10, "CVScriptGameEventListener::m_Listeners offset");
static_assert(sizeof(CVScriptGameEventListener) == 0x50, "CVScriptGameEventListener size");
