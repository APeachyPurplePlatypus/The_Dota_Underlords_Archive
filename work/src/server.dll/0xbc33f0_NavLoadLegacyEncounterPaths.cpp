// src: guess - reads legacy CNavArea hiding spots (server.dll:0xbc2e20, 1477 B, 5 chained chunks)
//      and encounter paths (server.dll:0xbc33f0, 2038 B, 5 chained chunks) from CUtlBuffer.
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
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

inline float CUtlBuffer::GetFloat() {
    float f;
    GetType(f);
    return f;
}

struct NavLegacyHidingSpot_t {
    uint32_t m_nID;   // +0x00
    Vector m_vPos;    // +0x04
    uint8_t m_nFlags; // +0x10
};
static_assert(sizeof(NavLegacyHidingSpot_t) == 0x14, "NavLegacyHidingSpot_t size");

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
    NavLegacyAreaData_t() : m_nNextHidingSpotID(0) {}

    CUtlVector<NavLegacyHidingSpot_t> m_vecHidingSpots; // +0x00
    uint32_t m_nNextHidingSpotID;                       // +0x18
    CUtlVector<NavLegacyEncounterPath_t> m_vecPaths;    // +0x20
    float m_flEarliestOccupyTime[2];                    // +0x38
};
static_assert(offsetof(NavLegacyAreaData_t, m_vecPaths) == 0x20, "NavLegacyAreaData_t::m_vecPaths");
static_assert(offsetof(NavLegacyAreaData_t, m_flEarliestOccupyTime) == 0x38, "NavLegacyAreaData_t::m_flEarliestOccupyTime");
static_assert(sizeof(NavLegacyAreaData_t) == 0x40, "NavLegacyAreaData_t size");

// server.dll:0xbc2e20 (1477 B, 5 chained chunks); guess: name
bool NavLoadLegacyHidingSpots(CUtlBuffer& buf, int nVersion, NavLegacyAreaData_t* pOutData) {
    if (nVersion <= 1) {
        return false;
    }

    NavLegacyAreaData_t dummy;
    NavLegacyAreaData_t* pDest = pOutData ? pOutData : &dummy;

    unsigned char nCount = buf.GetUnsignedChar();
    pDest->m_vecHidingSpots.SetCountNonDestructively(nCount);

    for (int i = 0; i < nCount; ++i) {
        unsigned int nID = buf.GetUnsignedInt();
        pDest->m_vecHidingSpots[i].m_nID = nID;
        pDest->m_vecHidingSpots[i].m_vPos.x = buf.GetFloat();
        pDest->m_vecHidingSpots[i].m_vPos.y = buf.GetFloat();
        pDest->m_vecHidingSpots[i].m_vPos.z = buf.GetFloat();
        pDest->m_vecHidingSpots[i].m_nFlags = buf.GetUnsignedChar();

        if (nID >= pDest->m_nNextHidingSpotID) {
            pDest->m_nNextHidingSpotID = nID + 1;
        }
    }

    return true;
}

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
