// src: disasm + RTTI NavBoundarySeg_t (server.dll:0xbc6da0, 542 B, 6-chunk; called by 0xbc7d20).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <functional>
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib/vector.h"

struct Vector2D {
    float x, y;
};

struct NavBoundarySeg_t {
    Vector m_vStart;
    Vector m_vEnd;
    int m_nVisitStamp;
};
static_assert(sizeof(NavBoundarySeg_t) == 0x1c, "NavBoundarySeg_t size");

struct NavBoundaryGridCell_t {
    uint16_t m_nCount;
    uint16_t m_nFirst;
    uint16_t m_nCapacity;
};
static_assert(sizeof(NavBoundaryGridCell_t) == 6, "NavBoundaryGridCell_t size");

static inline int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static inline float MinFloat(float a, float b) { return a < b ? a : b; }
static inline float MaxFloat(float a, float b) { return a > b ? a : b; }

// src: guess - 18x18 spatial hash grid over NavBoundarySeg_t (methods at server.dll:0xbc6da0, 0xbc7d20)
class CNavBoundarySegGrid {
public:
    static const int kGridDim = 18;

    void ForEachSegmentInBounds(const Vector2D& vStart, const Vector2D& vEnd, const std::function<void(int, const NavBoundarySeg_t&)>& fnCallback);

    int m_nQueryStamp;
    Vector2D m_vGridMin;
    Vector2D m_vGridMax;
    float m_flCellSize;
    int m_nGridWidth;
    int m_nGridHeight;
    int m_nCellCount;
    int m_nFlags;
    NavBoundaryGridCell_t m_Cells[kGridDim * kGridDim];
    NavBoundarySeg_t* m_pSegBase;
    NavBoundarySeg_t** m_ppCellSegs;
    int m_nSegCount;
    const NavBoundarySeg_t* m_pSegs;
};
static_assert(offsetof(CNavBoundarySegGrid, m_Cells) == 0x28, "m_Cells offset");
static_assert(offsetof(CNavBoundarySegGrid, m_pSegBase) == 0x7c0, "m_pSegBase offset");
static_assert(offsetof(CNavBoundarySegGrid, m_ppCellSegs) == 0x7c8, "m_ppCellSegs offset");

// src: guess - iterates all unique boundary segments overlapping the 2D AABB of [vStart, vEnd] (server.dll:0xbc6da0)
void CNavBoundarySegGrid::ForEachSegmentInBounds(const Vector2D& vStart, const Vector2D& vEnd, const std::function<void(int, const NavBoundarySeg_t&)>& fnCallback) {
    if (m_nCellCount <= 0)
        return;

    ++m_nQueryStamp;
    float flInvCellSize = 1.0f / m_flCellSize;
    int nMinX = ClampInt(static_cast<int>((MinFloat(vStart.x, vEnd.x) - m_vGridMin.x) * flInvCellSize), 0, m_nGridWidth - 1);
    int nMaxX = ClampInt(static_cast<int>((MaxFloat(vStart.x, vEnd.x) - m_vGridMin.x) * flInvCellSize), 0, m_nGridWidth - 1);
    int nMinY = ClampInt(static_cast<int>((MinFloat(vEnd.y, vStart.y) - m_vGridMin.y) * flInvCellSize), 0, m_nGridHeight - 1);
    int nMaxY = ClampInt(static_cast<int>((MaxFloat(vEnd.y, vStart.y) - m_vGridMin.y) * flInvCellSize), 0, m_nGridHeight - 1);

    for (int x = nMinX; x <= nMaxX; ++x) {
        for (int y = nMinY; y <= nMaxY; ++y) {
            const NavBoundaryGridCell_t& cell = m_Cells[y * m_nGridWidth + x];
            int nCount = cell.m_nCount;
            int nFirst = cell.m_nFirst;
            for (int i = 0; i < nCount; ++i) {
                NavBoundarySeg_t* pSeg = m_ppCellSegs[nFirst + i];
                if (pSeg->m_nVisitStamp == m_nQueryStamp)
                    continue;
                int nSegIdx = static_cast<int>(pSeg - m_pSegBase);
                fnCallback(nSegIdx, *pSeg);
                pSeg->m_nVisitStamp = m_nQueryStamp;
            }
        }
    }
}
