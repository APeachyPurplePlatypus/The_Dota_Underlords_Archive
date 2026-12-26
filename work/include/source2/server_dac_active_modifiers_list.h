#pragma once
// src: RTTI (.?AVCDAC_ActiveModifiersList@@, .?AVIGameSystem@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads entity_common.h read-only.
// Standalone Source 2 server CDAC_ActiveModifiersList header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "entity_common.h"

namespace DACActiveModifiersDetail {

template <typename T>
struct CActiveModifiersMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000 };

    // forceinline: inlined CUtlMemory::~CUtlMemory in CDAC_ActiveModifiersList scalar dtor
    __forceinline ~CActiveModifiersMemory() { Purge(); }

    // forceinline: inlined CUtlMemory::Purge in CDAC_ActiveModifiersList scalar dtor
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
struct CActiveModifiersVector {
    // forceinline: inlined CUtlVector::~CUtlVector in CDAC_ActiveModifiersList scalar dtor
    __forceinline ~CActiveModifiersVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int m_Size;                         // +0x00
    CActiveModifiersMemory<T> m_Memory; // +0x08
};

} // namespace DACActiveModifiersDetail

// ---- CDAC_ActiveModifiersList (sizeof 0x3f0, base IGameSystem) ----
class CDAC_ActiveModifiersList : public IGameSystem {
public:
    CDAC_ActiveModifiersList();

    uint64_t m_nSystemMeta10;                                             // +0x010
    DACActiveModifiersDetail::CActiveModifiersVector<void*> m_vecModifiers; // +0x018..+0x030
    CUtlVectorRaw m_vecModifierBuckets[40];                               // +0x030..+0x3f0
};
static_assert(offsetof(CDAC_ActiveModifiersList, m_vecModifiers) == 0x018, "m_vecModifiers");
static_assert(sizeof(CDAC_ActiveModifiersList) == 0x3f0, "CDAC_ActiveModifiersList size");
