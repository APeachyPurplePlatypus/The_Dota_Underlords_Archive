// src: guess - atexit destructor for a global struct holding two CUtlVector<T> members
//      (server.dll:0xc3fa00 / client.dll:0xc78a30, 259 B x2 = 518 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CGlobalHeadC3FA00 {
    CUtlString m_Name;   // +0x00
    uint64_t m_nField08; // +0x08
};

struct CGlobalVecPairC3FA00 : public CGlobalHeadC3FA00 {
    CUtlVectorKV3<uint64_t> m_Vec10; // +0x10..+0x28
    CUtlVectorKV3<uint64_t> m_Vec28; // +0x28..+0x40
};
static_assert(offsetof(CGlobalVecPairC3FA00, m_Vec10) == 0x10, "m_Vec10");
static_assert(offsetof(CGlobalVecPairC3FA00, m_Vec28) == 0x28, "m_Vec28");

CGlobalVecPairC3FA00 g_GlobalVecPairC3FA00; // src: server.dll:0x11f69d8

void AtExitDestroyGlobalVecPairC3FA00() {
    g_GlobalVecPairC3FA00.~CGlobalVecPairC3FA00();
}
