#pragma once
// Standalone Source 2 navlib spatial grid cell cleanup and area filter debug-draw declarations.
// src: RTTI (.?AVCNavMesh@@, .?AVCNavArea@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xbab3e0 (229 B, 3ch, exact-refs) and
//      server.dll:0xbaf5c0 (221 B, 3ch).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads tier0_memalloc.h and navlib_volumes.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/navlib_volumes.h"

// ---- 1) CNavSpatialGridCells::ClearGrid (server.dll:0xbab3e0, 229 B, 3ch, exact-refs) ----

// src: server.dll:0xbab3e0 (CUtlMemory external/read-only mask 0xc0000000 inside each spatial grid cell)
struct CNavCellUtlMemory {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CNavCellUtlMemory() { Purge(); }
};
static_assert(sizeof(CNavCellUtlMemory) == 0x10, "CNavCellUtlMemory size");

// src: server.dll:0xbab3e0 (0x18-byte per-cell CUtlVector<CNavArea*> inside CNavSpatialGrid)
struct CNavGridCell {
    int32_t m_Size;
    CNavCellUtlMemory m_Memory;

    ~CNavGridCell() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CNavGridCell) == 0x18, "CNavGridCell size");

// src: server.dll:0xbab3e0 (229 B, 3ch, exact-refs: 0xbab3e0, 0xbab401, 0xbab4b0)
struct CNavSpatialGridCells {
    int32_t m_Size;
    CNavGridCell* m_pElements;

    void ClearGrid(); // src: server.dll:0xbab3e0 (229 B, 3ch, exact-refs)
};
static_assert(offsetof(CNavSpatialGridCells, m_pElements) == 0x08, "CNavSpatialGridCells::m_pElements");

// ---- 2) CNavAreaFilter::TestArea (server.dll:0xbaf5c0, 221 B, 3ch) ----

// src: server.dll:0xbaf5c0 (RGBA debug draw color passed by value to INavDebugDrawer::DrawArea)
struct NavDebugColor_t {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    NavDebugColor_t(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_)
        : r(r_), g(g_), b(b_), a(a_) {}
};
static_assert(sizeof(NavDebugColor_t) == 4, "NavDebugColor_t size");

// src: server.dll:0xbaf5c0 (CNavArea 64-bit attribute mask at +0x88)
struct CNavAreaAttrEntry {
    // RULE-EXCEPTION: filler-member, opaque 0x88-byte CNavArea prefix unread by server.dll:0xbaf5c0
    uint8_t m_aAreaPrefixOpaque[0x88];
    uint64_t m_nAttributes; // +0x88
};
static_assert(offsetof(CNavAreaAttrEntry, m_nAttributes) == 0x88, "CNavAreaAttrEntry::m_nAttributes");

// src: server.dll:0xbaf5c0 (custom filter callback at CNavAreaFilter+0x48, slot 2 +0x10)
class INavCustomAreaFilter {
public:
    virtual ~INavCustomAreaFilter() = 0;
    virtual void OnFilterReset() = 0;
    virtual bool AllowArea(CNavAreaAttrEntry* pArea) = 0; // slot 2 (+0x10)
};

// src: server.dll:0xbaf5c0 (nav debug drawer global interface, slot 1 +0x08 DrawArea)
class INavDebugDrawer {
public:
    virtual ~INavDebugDrawer() = 0;
    virtual void DrawArea(
        CNavAreaAttrEntry* pArea,
        NavDebugColor_t color,
        float flDuration,
        int nFilled,
        const Vector* pOffset,
        float flZOffset
    ) = 0; // slot 1 (+0x08)
};

extern INavDebugDrawer* g_pNavDebugDrawer; // src: server.dll:0x125a1c8
extern Vector g_vecNavZeroOffset;          // src: server.dll:0x12557a0

// src: server.dll:0xbaf5c0 (221 B, 3ch: 0xbaf5c0, 0xbaf5d9, 0xbaf620)
struct CNavAreaFilter {
    uint64_t m_nRequiredAttrs;        // +0x00
    uint64_t m_nBlockedAttrs;         // +0x08
    // RULE-EXCEPTION: filler-member, opaque 0x38-byte filter parameters unread by server.dll:0xbaf5c0
    uint8_t m_aFilterParamsOpaque[0x38];
    INavCustomAreaFilter* m_pCustom;  // +0x48
    bool m_bDebugDraw;                // +0x50

    bool TestArea(CNavAreaAttrEntry* pArea); // src: server.dll:0xbaf5c0 (221 B, 3ch)
};
static_assert(offsetof(CNavAreaFilter, m_pCustom) == 0x48, "CNavAreaFilter::m_pCustom");
static_assert(offsetof(CNavAreaFilter, m_bDebugDraw) == 0x50, "CNavAreaFilter::m_bDebugDraw");
