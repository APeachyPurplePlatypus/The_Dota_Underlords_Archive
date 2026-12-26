// src: STL std::sort instantiations discovered via NINTHER_40 scan on server.dll:
//      1) server.dll:0x37f440 (412 B, 5ch) + 0x37b620 (1,055 B) - SortObjByOrder* (>= comparator)
//      2) server.dll:0x37f5e0 (664 B, 7ch) + 0x37e480 (535 B)   - SortBoardCellObj* (y*8+x asc)
//      3) server.dll:0x41ebd0 (917 B, 3ch) + 0x419600 (607 B)   - SortPairKey24* (int32 +0x00, int32 +0x04 asc)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. server.dll:0x37f440 (412 B) & 0x37b620 (1,055 B) ---
// Shipped binary compares (a->m_nOrder >= b->m_nOrder).
struct SortObjByOrder {
    uint64_t m_ullField00;
    int32_t m_nField08;
    int32_t m_nOrder; // +0x0c
};
static_assert(offsetof(SortObjByOrder, m_nOrder) == 0x0c, "m_nOrder");

struct SortObjByOrderGreaterEqual {
    bool operator()(const SortObjByOrder* a, const SortObjByOrder* b) const {
        return a->m_nOrder >= b->m_nOrder;
    }
};

void ForceSortObjsByOrder(SortObjByOrder** pFirst, SortObjByOrder** pLast) {
    std::sort(pFirst, pLast, SortObjByOrderGreaterEqual{});
}

// --- 2. server.dll:0x37f5e0 (664 B) & 0x37e480 (535 B) ---
struct SortBoardCellObj {
    int32_t m_nField00;
    int32_t m_nX; // +0x04
    int32_t m_nY; // +0x08
};
static_assert(offsetof(SortBoardCellObj, m_nX) == 0x04, "m_nX");
static_assert(offsetof(SortBoardCellObj, m_nY) == 0x08, "m_nY");

struct SortBoardCellLess {
    bool operator()(const SortBoardCellObj* a, const SortBoardCellObj* b) const {
        int nCellA = a->m_nY * 8 + a->m_nX;
        int nCellB = b->m_nY * 8 + b->m_nX;
        return nCellA < nCellB;
    }
};

void ForceSortBoardCells(SortBoardCellObj** pFirst, SortBoardCellObj** pLast) {
    std::sort(pFirst, pLast, SortBoardCellLess{});
}

// --- 3. server.dll:0x41ebd0 (917 B) & 0x419600 (607 B) ---
struct SortPairKey24 {
    int32_t m_nPrimary;   // +0x00
    int32_t m_nSecondary; // +0x04
    uint64_t m_ullData0;  // +0x08
    uint64_t m_ullData1;  // +0x10

    bool operator<(const SortPairKey24& other) const {
        if (m_nPrimary < other.m_nPrimary) {
            return true;
        }
        if (m_nPrimary > other.m_nPrimary) {
            return false;
        }
        return m_nSecondary < other.m_nSecondary;
    }
};
static_assert(sizeof(SortPairKey24) == 0x18, "SortPairKey24 size");

void ForceSortPairKey24(SortPairKey24* pFirst, SortPairKey24* pLast) {
    std::sort(pFirst, pLast);
}
