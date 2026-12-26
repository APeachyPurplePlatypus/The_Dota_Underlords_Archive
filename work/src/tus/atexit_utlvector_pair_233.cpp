// src: guess - atexit destructor for a global pair of CUtlVector<T> members
//      (server.dll:0xc44410 / client.dll:0xc73c10 / host.dll:0x2cb930, 233 B each).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CGlobalVecPair233 {
    CUtlVectorKV3<uint64_t> m_Vec00; // +0x00..+0x18
    CUtlVectorKV3<uint64_t> m_Vec18; // +0x18..+0x30
};
static_assert(offsetof(CGlobalVecPair233, m_Vec18) == 0x18, "m_Vec18");

CGlobalVecPair233 g_GlobalVecPair233;

void AtExitDestroyGlobalVecPair233() {
    g_GlobalVecPair233.~CGlobalVecPair233();
}
