#pragma once
// CRecipeUtlMemory / CRecipeUtlVector: container stand-ins moved unchanged out of econ_dynamic_recipe.h (i13, 2026-11-28)
// so that anim_saverestore_g10.h can use them without pulling in IEconTool (econ_item_tools.h includes the tier1
// container headers, whose extern "C" LoggingSystem_* declarations clash with saverestore_filesystem.h's).
// src: RTTI .?AVCRecipeComponentMatchingIterator@@ (vector members at +0x20/+0x38), see econ_dynamic_recipe.h.
// TODO (shared-header protocol): convert users to the shared CUtlVector/CUtlMemory once i6's SDK form lands.
#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"

template <typename T>
struct CRecipeUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    enum {
        EXTERNAL_FLAGS = 0xC0000000,
    };

    CRecipeUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    ~CRecipeUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(EXTERNAL_FLAGS)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct CRecipeUtlVector {
    int32_t m_Size;                // +0x00
    CRecipeUtlMemory<T> m_Memory;  // +0x08

    CRecipeUtlVector() : m_Size(0), m_Memory() {}
    ~CRecipeUtlVector() { Purge(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t Count() const { return m_Size; }
};
static_assert(sizeof(CRecipeUtlVector<void*>) == 0x18, "CRecipeUtlVector size");
