// src: RTTI (.?AVCNavGenerator@@ in server.dll);
//      server.dll:0xa0af40 (233 B) - CNavGenerator::~CNavGenerator().

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CNavGenerator {
public:
    CNavGenerator() {}
    virtual ~CNavGenerator() {
        g_pMemAlloc->Free(m_pField98);
    }

    uint64_t m_aFields08[4];         // +0x08..+0x28
    CUtlVectorKV3<uint64_t> m_Vec28; // +0x28..+0x40
    uint64_t m_aFields40[2];         // +0x40..+0x50
    CUtlVectorKV3<uint64_t> m_Vec50; // +0x50..+0x68
    uint64_t m_aFields68[6];         // +0x68..+0x98
    void* m_pField98;                // +0x98
};
static_assert(offsetof(CNavGenerator, m_Vec28) == 0x28, "m_Vec28");
static_assert(offsetof(CNavGenerator, m_Vec50) == 0x50, "m_Vec50");
static_assert(offsetof(CNavGenerator, m_pField98) == 0x98, "m_pField98");

CNavGenerator* MakeNavGenerator() {
    return new CNavGenerator();
}
