#pragma once
// src: RTTI (.?AVCTraceFilterAgainstEntityList@@, .?AVCTraceFilter@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h read-only.
// Standalone Source 2 server CTraceFilter & CTraceFilterAgainstEntityList header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "tier0_memalloc.h"

namespace TraceFilterEntityListDetail {

template <typename T>
struct CTraceEntityListMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000 };

    // forceinline: inlined CUtlMemory::~CUtlMemory in CTraceFilterAgainstEntityList scalar dtor
    __forceinline ~CTraceEntityListMemory() { Purge(); }

    // forceinline: inlined CUtlMemory::Purge in CTraceFilterAgainstEntityList scalar dtor
    __forceinline void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c
};

template <typename T>
struct CTraceEntityListVector {
    // forceinline: inlined CUtlVector::~CUtlVector in CTraceFilterAgainstEntityList scalar dtor
    __forceinline ~CTraceEntityListVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int m_Size;                         // +0x00
    CTraceEntityListMemory<T> m_Memory; // +0x08
};

} // namespace TraceFilterEntityListDetail

// ---- CTraceFilter (sizeof 0x30) ----
class CTraceFilter {
public:
    virtual ~CTraceFilter() {}

    uint64_t m_nInteractsWith;     // +0x08
    uint64_t m_nInteractsExclude;  // +0x10
    uint64_t m_nInteractsAs;       // +0x18
    uint32_t m_nOwnerIds[2];       // +0x20
    uint16_t m_nHierarchyIds[2];   // +0x28
    uint16_t m_nObjectSetMask;     // +0x2c
    uint8_t m_nCollisionGroup;     // +0x2e
    uint8_t m_nFlags;              // +0x2f
};
static_assert(sizeof(CTraceFilter) == 0x30, "CTraceFilter size");

// ---- CTraceFilterAgainstEntityList (sizeof 0x48, base CTraceFilter 0x30) ----
class CTraceFilterAgainstEntityList : public CTraceFilter {
public:
    CTraceFilterAgainstEntityList();

    TraceFilterEntityListDetail::CTraceEntityListVector<void*> m_vecEntities; // +0x30..+0x48
};
static_assert(offsetof(CTraceFilterAgainstEntityList, m_vecEntities) == 0x30, "m_vecEntities");
static_assert(sizeof(CTraceFilterAgainstEntityList) == 0x48, "CTraceFilterAgainstEntityList size");
