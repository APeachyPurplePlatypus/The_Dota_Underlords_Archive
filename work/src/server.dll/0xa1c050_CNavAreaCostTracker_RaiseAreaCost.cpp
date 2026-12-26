// src: disasm server.dll:0xa1c050..0xa1c1ff (431 B, 9 chunks); called by navlib 0xa46202 to raise a
//      CNavArea byte weight at +0xad using ceilf clamped to [0, 255] and track newly non-zero areas.
// guess: class and method names (CNavAreaCostTracker::RaiseAreaCost, m_nAvoidanceCost at +0xad).
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

struct NavLadderLists_t;

// Mirrors CNavArea from work/include/source2/navlib_volumes.h with the +0xac uint16_t split into
// its two byte fields (+0xac and +0xad) as read/written by server.dll:0xa1c050.
struct CNavAreaCostView {
    void* m_pVTable;                 // +0x00
    Vector m_aVerts[8];              // +0x08
    float m_flArea;                  // +0x68
    int8_t m_nVertCount;             // +0x6c
    uint32_t m_nHullIndex;           // +0x70
    uint32_t m_nAreaFlags74;         // +0x74
    uint32_t m_nBlockFlags;          // +0x78
    uint32_t m_nID;                  // +0x7c
    uint32_t m_nPlace;               // +0x80
    uint32_t m_nAreaState84;         // +0x84
    uint64_t m_nAttributeFlags;      // +0x88
    NavLadderLists_t* m_pLadders;    // +0x90
    void* m_pHidingSpots;            // +0x98
    uint64_t m_nSearchStateA0;       // +0xa0
    uint32_t m_nSearchStateA8;       // +0xa8
    uint8_t m_nLightIntensityLo;     // +0xac
    uint8_t m_nAvoidanceCost;        // +0xad
    uint8_t m_nOpenListMarker;       // +0xae
};
static_assert(offsetof(CNavAreaCostView, m_nAvoidanceCost) == 0xad, "m_nAvoidanceCost offset");

class CNavAreaCostTracker {
public:
    void RaiseAreaCost(CNavAreaCostView* pArea, float flCost);

    CUtlVector<CNavAreaCostView*> m_vecAreas;
};

// server.dll:0xa1c050 (431 B, 9 chunks)
void CNavAreaCostTracker::RaiseAreaCost(CNavAreaCostView* pArea, float flCost) {
    float flCurrent = static_cast<float>(pArea->m_nAvoidanceCost);
    if (flCurrent >= flCost) {
        return;
    }

    if (flCurrent == 0.0f) {
        if (m_vecAreas.Find(pArea) < 0) {
            m_vecAreas.AddToTail(pArea);
        }
    }

    if (flCost <= 0.0f) {
        pArea->m_nAvoidanceCost = 0;
    } else if (flCost < 255.0f) {
        pArea->m_nAvoidanceCost = static_cast<uint8_t>(ceilf(flCost));
    } else {
        pArea->m_nAvoidanceCost = 255;
    }
}
