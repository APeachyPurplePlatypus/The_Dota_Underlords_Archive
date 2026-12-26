// src: guess - ~CUtlVectorFixedGrowable<T, 1024>() for a 0x30-byte polymorphic element
//      (server.dll:0x2d8c50, 207 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CUtlVectorFG1024Elem {
    virtual ~CUtlVectorFG1024Elem();
    uint64_t m_aFields[5];
};
static_assert(sizeof(CUtlVectorFG1024Elem) == 0x30, "CUtlVectorFG1024Elem size");

struct CUtlVectorFG1024Elem48 {
    int m_Size;
    CUtlMemoryFixedGrowableKV3<CUtlVectorFG1024Elem, 1024> m_Memory;

    void RemoveAll() {
        for (int64_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CUtlVectorFG1024Elem();
        }
        m_Size = 0;
    }

    ~CUtlVectorFG1024Elem48() {
        RemoveAll();
        m_Memory.Purge();
    }
};

void DestroyUtlVectorFixedGrowable1024Elem48(CUtlVectorFG1024Elem48* pVec) {
    pVec->~CUtlVectorFG1024Elem48();
}
