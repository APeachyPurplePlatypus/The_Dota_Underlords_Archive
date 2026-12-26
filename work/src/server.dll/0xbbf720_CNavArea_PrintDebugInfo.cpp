// src: RTTI (`??_7CNavArea@@6B@`); str (`"NAV AREA\n"`, `"Center Position: %f, %f, %f\n"`,
//      `"Edge [ %d / %d ] connection count: %d\n"`, `"%s Ladder Count: %d\n"`,
//      `"Base Attribute Flags: 0x%016llx\n"`, `"Dynamic Attribute Flags: 0x%08x\n"`).
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "source2/mathlib_types.h"
#include "source2/tier1/utlbuffer.h"
#include <stddef.h>
#include <stdint.h>

class CNavArea;
class CNavLadder;

union NavLadderConnect_t {
    uint32_t m_nID;
    CNavLadder* m_pLadder;
};
static_assert(sizeof(NavLadderConnect_t) == 8, "NavLadderConnect_t size");

struct NavLadderList_t {
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    NavLadderConnect_t m_aLadders[1];
};

struct NavLadderLists_t {
    NavLadderList_t* m_pLists[2];
};

struct NavConnect_t {
    union {
        uint32_t m_nID;
        CNavArea* m_pArea;
    };
    uint8_t m_nEdgeIndex;
    uint8_t m_nReserved[7];
};
static_assert(sizeof(NavConnect_t) == 0x10, "NavConnect_t size");

struct NavConnectList_t {
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    NavConnect_t m_aConnects[1];
};

class CNavPoly {
public:
    virtual ~CNavPoly();

    Vector GetCenter() const { return m_vCenter; }

    Vector m_aVerts[4];   // +0x08..+0x38
    Vector m_vCenter;     // +0x38..+0x44
    Vector m_vNormal;     // +0x44..+0x50
    Vector m_vBoundsMin;  // +0x50..+0x5c
    Vector m_vBoundsMax;  // +0x5c..+0x68
    float m_flArea;       // +0x68
    int8_t m_nVertCount;  // +0x6c
    int8_t m_nPolyByte;   // +0x6d
    int16_t m_nHullIndex; // +0x6e
};
static_assert(offsetof(CNavPoly, m_vCenter) == 0x38, "CNavPoly::m_vCenter");
static_assert(offsetof(CNavPoly, m_nVertCount) == 0x6c, "CNavPoly::m_nVertCount");
static_assert(sizeof(CNavPoly) == 0x70, "CNavPoly size");

class CNavArea : public CNavPoly {
public:
    void PrintDebugInfo(CUtlBuffer& buf) const;

    uint32_t m_nPolyFlags;            // +0x70
    uint32_t m_nAreaFlags;            // +0x74
    uint32_t m_nBlockFlags;           // +0x78
    uint32_t m_nID;                   // +0x7c
    uint32_t m_nPlace;                // +0x80
    uint32_t m_nDynamicAttributeFlags;// +0x84
    uint64_t m_nBaseAttributeFlags;   // +0x88
    NavLadderLists_t* m_pLadders;     // +0x90
    void* m_pHidingSpots;             // +0x98
    uint64_t m_nSearchMarkerA0;       // +0xa0
    uint32_t m_nSearchMarkerA8;       // +0xa8
    uint16_t m_nLightIntensity;       // +0xac
    uint8_t m_nOpenListMarker;        // +0xae
    uint8_t m_nAreaBits;              // +0xaf
    NavConnectList_t* m_pConnect[8];  // +0xb0..+0xf0
};
static_assert(offsetof(CNavArea, m_nDynamicAttributeFlags) == 0x84, "CNavArea::m_nDynamicAttributeFlags");
static_assert(offsetof(CNavArea, m_nBaseAttributeFlags) == 0x88, "CNavArea::m_nBaseAttributeFlags");
static_assert(offsetof(CNavArea, m_pLadders) == 0x90, "CNavArea::m_pLadders");
static_assert(offsetof(CNavArea, m_pConnect) == 0xb0, "CNavArea::m_pConnect");

// server.dll:0xbbf720 (439 B)
void CNavArea::PrintDebugInfo(CUtlBuffer& buf) const {
    buf.Printf("\n");
    buf.Printf("NAV AREA\n");
    buf.Printf("--------\n");

    Vector vCenter = GetCenter();
    buf.Printf("Center Position: %f, %f, %f\n", vCenter.x, vCenter.y, vCenter.z);

    for (int i = 0; i < m_nVertCount; ++i) {
        uint32_t nCount = m_pConnect[i] ? m_pConnect[i]->m_nCount : 0;
        buf.Printf("Edge [ %d / %d ] connection count: %d\n", i, m_nVertCount, nCount);
    }

    char szLadderNames[2][16] = { "Up", "Down" };
    for (int i = 0; i < 2; ++i) {
        uint32_t nCount = 0;
        NavLadderList_t** ppList = m_pLadders ? &m_pLadders->m_pLists[i] : nullptr;
        if (ppList && *ppList) {
            nCount = (*ppList)->m_nCount;
        }
        buf.Printf("%s Ladder Count: %d\n", szLadderNames[i], nCount);
    }

    buf.Printf("Base Attribute Flags: 0x%016llx\n", m_nBaseAttributeFlags);
    buf.Printf("Dynamic Attribute Flags: 0x%08x\n", m_nDynamicAttributeFlags);
}
