// src: RTTI (.?AVCSource2Client@@ in client.dll; imp:tier0.dll!Plat_FloatTime)
// Reconstructed Source 2 CSource2Client method (1 RVA in client.dll):
//   CheckInterval (0x81de40, 145 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`)
// Area-canonical /d2OptimizeMagicStatics-: client.dll:0x81de40 < 0xa44650 with inline `jle` static guard.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

extern "C" {
__declspec(dllimport) double Plat_FloatTime();
}

struct ClientIntervalConVar_t {
    uint8_t m_OpaqueHead[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_flInterval (+0x54)
    float m_flInterval;         // +0x54
};
static_assert(offsetof(ClientIntervalConVar_t, m_flInterval) == 0x54, "m_flInterval offset");
extern ClientIntervalConVar_t* g_pClientIntervalConVar; // src: client.dll:0x1169da8

// client.dll:0x81de40 (145 B)
bool CSource2Client::CheckInterval() {
    static float s_flLastCheckTime = static_cast<float>(Plat_FloatTime());
    float flNow = static_cast<float>(Plat_FloatTime());
    if (flNow - s_flLastCheckTime >= g_pClientIntervalConVar->m_flInterval) {
        s_flLastCheckTime = flNow;
    }
    return false;
}
