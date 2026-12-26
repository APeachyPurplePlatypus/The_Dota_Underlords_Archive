// src: guess - CUtlVector scalar deleting destructor (client.dll:0x200030, 144 B, game, 14.29.30148)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

extern void SizedDelete(void* pMem, size_t nBytes); // src: client.dll:0xacbeb0

struct UtlMemoryBase_t {
    enum {
        EXTERNAL_BUFFER_MARKER = 1 << 30,
        EXTERNAL_CONST_BUFFER_MARKER = 1 << 31,
    };

    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & (EXTERNAL_BUFFER_MARKER | EXTERNAL_CONST_BUFFER_MARKER)) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~UtlMemoryBase_t() {
        Purge();
    }
};

struct UtlVectorRaw_t {
    int32_t m_nField00;       // +0x00
    int32_t m_nPad04;         // +0x04
    int32_t m_Size;           // +0x08
    int32_t m_nPad0c;         // +0x0c
    UtlMemoryBase_t m_Memory; // +0x10

    ~UtlVectorRaw_t() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVectorRaw_t) == 0x20, "UtlVectorRaw_t");

// src: guess - scalar deleting destructor clearing m_Size and purging CUtlMemory
void UtlVectorScalarDeletingDtor(UtlVectorRaw_t* pThis, bool bDelete) {
    pThis->~UtlVectorRaw_t();
    if (bDelete) {
        SizedDelete(pThis, sizeof(UtlVectorRaw_t));
    }
}
