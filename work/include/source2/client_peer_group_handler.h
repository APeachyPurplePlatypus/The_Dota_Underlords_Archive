#pragma once
// src: RTTI (.?AVIPeerGroupHandler@@ in client.dll:0x7fb9b0)
// Canonical Source 2 IPeerGroupHandler header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"

struct CPeerGroupHandlerList {
    uint64_t m_nReserved00;     // +0x00
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14
    uint8_t m_Opaque18[0x18];   // +0x18..+0x30 // RULE-EXCEPTION: filler-member, opaque peer group handler list tail (sizeof 0x30)

    void RemoveAll(); // src: client.dll:0x2eac80

    ~CPeerGroupHandlerList() {
        RemoveAll();
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(offsetof(CPeerGroupHandlerList, m_pMemory) == 0x08, "CPeerGroupHandlerList::m_pMemory");
static_assert(offsetof(CPeerGroupHandlerList, m_nGrowSize) == 0x14, "CPeerGroupHandlerList::m_nGrowSize");
static_assert(sizeof(CPeerGroupHandlerList) == 0x30, "CPeerGroupHandlerList size");

class IPeerGroupHandler {
public:
    uint8_t m_Opaque08[0x18];       // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque peer group handler header before list (+0x20)
    CPeerGroupHandlerList m_List;   // +0x20..+0x50

    virtual ~IPeerGroupHandler(); // src: client.dll:0x7fb9b0
};
static_assert(offsetof(IPeerGroupHandler, m_List) == 0x20, "IPeerGroupHandler::m_List");
static_assert(sizeof(IPeerGroupHandler) == 0x50, "IPeerGroupHandler size");
