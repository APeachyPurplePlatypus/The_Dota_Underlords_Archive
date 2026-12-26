// src: guess - reads legacy team earliest-occupy float pair from CUtlBuffer for nav versions <= 17 (server.dll:0xbc2c60, 448 B, 4 chained chunks)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlvector.h"

struct NavLegacySubEntry_t {
    uint64_t m_nKey;
    uint64_t m_nMeta;
    CUtlVector<uint32_t> m_vecEntries;
};
static_assert(sizeof(NavLegacySubEntry_t) == 0x28, "NavLegacySubEntry_t size");

struct NavLegacyAreaData_t {
    NavLegacyAreaData_t() : m_nFlags(0) {}

    CUtlVector<uint32_t> m_vecPrimary;          // +0x00
    int32_t m_nFlags;                           // +0x18
    CUtlVector<NavLegacySubEntry_t> m_vecExtra; // +0x20
    float m_flEarliestOccupyTime[2];            // +0x38
};
static_assert(offsetof(NavLegacyAreaData_t, m_vecExtra) == 0x20, "NavLegacyAreaData_t::m_vecExtra");
static_assert(offsetof(NavLegacyAreaData_t, m_flEarliestOccupyTime) == 0x38, "NavLegacyAreaData_t::m_flEarliestOccupyTime");
static_assert(sizeof(NavLegacyAreaData_t) == 0x40, "NavLegacyAreaData_t size");

// server.dll:0xbc2c60 (448 B, 4 chained chunks)
void NavLoadLegacyOccupyTimes(CUtlBuffer& buf, int nVersion, NavLegacyAreaData_t* pOutData) {
    if (nVersion > 17) {
        return;
    }

    NavLegacyAreaData_t dummy;
    NavLegacyAreaData_t* pDest = pOutData ? pOutData : &dummy;
    for (int i = 0; i < 2; ++i) {
        float flTime;
        buf.GetType(flTime);
        pDest->m_flEarliestOccupyTime[i] = flTime;
    }
}
