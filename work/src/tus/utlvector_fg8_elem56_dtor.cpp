// src: guess - ~CUtlVectorFixedGrowable<T, 8>() for a 0x38-byte polymorphic element
//      (client.dll:0x6ae0f0, 191 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CUtlVectorFG8Elem56 {
    virtual ~CUtlVectorFG8Elem56();
    uint64_t m_aFields[6];
};
static_assert(sizeof(CUtlVectorFG8Elem56) == 0x38, "CUtlVectorFG8Elem56 size");

struct CUtlVectorFG8Elem56Vec {
    int m_Size;
    CUtlMemoryFixedGrowableKV3<CUtlVectorFG8Elem56, 8> m_Memory;

    void RemoveAll() {
        for (int64_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CUtlVectorFG8Elem56();
        }
        m_Size = 0;
    }

    ~CUtlVectorFG8Elem56Vec() {
        RemoveAll();
        m_Memory.Purge();
    }
};

void DestroyUtlVectorFixedGrowable8Elem56(CUtlVectorFG8Elem56Vec* pVec) {
    pVec->~CUtlVectorFG8Elem56Vec();
}
