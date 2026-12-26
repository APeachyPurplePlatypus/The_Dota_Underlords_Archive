// src: guess - reads legacy CNavArea encounter paths from CUtlBuffer for nav versions > 3 (server.dll:0xbc33f0, 2038 B, 5 chained chunks)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlvector.h"

inline unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        c = (unsigned char)GetUnsignedShort();
    }
    return c;
}

inline unsigned int CUtlBuffer::GetUnsignedInt() {
    unsigned int u;
    GetType(u);
    return u;
}

struct NavLegacySpotOrder_t {
    uint32_t m_nAreaID;
    float m_flT;
};
static_assert(sizeof(NavLegacySpotOrder_t) == 0x08, "NavLegacySpotOrder_t size");

struct NavLegacyEncounterPath_t {
    uint32_t m_nFromAreaID;                   // +0x00
    uint32_t m_nToAreaID;                     // +0x04
    uint32_t m_nFromDir;                      // +0x08
    uint32_t m_nToDir;                        // +0x0c
    CUtlVector<NavLegacySpotOrder_t> m_vecSpots; // +0x10
};
static_assert(sizeof(NavLegacyEncounterPath_t) == 0x28, "NavLegacyEncounterPath_t size");

struct NavLegacyAreaData_t {
    NavLegacyAreaData_t() : m_nFlags(0) {}

    CUtlVector<uint32_t> m_vecPrimary;               // +0x00
    int32_t m_nFlags;                                // +0x18
    CUtlVector<NavLegacyEncounterPath_t> m_vecPaths; // +0x20
    float m_flEarliestOccupyTime[2];                 // +0x38
};
static_assert(offsetof(NavLegacyAreaData_t, m_vecPaths) == 0x20, "NavLegacyAreaData_t::m_vecPaths");
static_assert(offsetof(NavLegacyAreaData_t, m_flEarliestOccupyTime) == 0x38, "NavLegacyAreaData_t::m_flEarliestOccupyTime");
static_assert(sizeof(NavLegacyAreaData_t) == 0x40, "NavLegacyAreaData_t size");

// server.dll:0xbc33f0 (2038 B, 5 chained chunks)
bool NavLoadLegacyEncounterPaths(CUtlBuffer& buf, int nVersion, NavLegacyAreaData_t* pOutData) {
    if (nVersion <= 3) {
        return false;
    }

    NavLegacyAreaData_t dummy;
    NavLegacyAreaData_t* pDest = pOutData ? pOutData : &dummy;

    unsigned int nCount = buf.GetUnsignedInt();
    pDest->m_vecPaths.SetCountNonDestructively(nCount);

    for (unsigned int i = 0; i < nCount; ++i) {
        NavLegacyEncounterPath_t& path = pDest->m_vecPaths[i];
        path.m_nFromAreaID = buf.GetUnsignedInt();
        path.m_nFromDir = buf.GetUnsignedChar();
        path.m_nToAreaID = buf.GetUnsignedInt();
        path.m_nToDir = buf.GetUnsignedChar();

        unsigned int nSpotCount = buf.GetUnsignedChar();
        path.m_vecSpots.SetCountNonDestructively(nSpotCount);

        for (unsigned int j = 0; j < nSpotCount; ++j) {
            NavLegacySpotOrder_t& spot = path.m_vecSpots[j];
            spot.m_nAreaID = buf.GetUnsignedInt();
            spot.m_flT = (float)buf.GetUnsignedChar() / 255.0f;
        }
    }

    return true;
}
