// src: STL std::sort / std::_Guess_median_unchecked / std::_Partition_by_median_guess_unchecked:
//      1) server.dll:0x230400 (int*, std::less<>) + caller 0x22f940
//      2) server.dll:0xbb0b20 (Entry16*, {int a,b; uint64_t c;}) + caller 0xbb0d50
//      3) server.dll:0x9d7040 (Entry24*, {uint32_t k; uint64_t v1,v2;}) + twin client.dll:0x930010 + caller 0x9d6150
//      4) server.dll:0x720f80 (int*, index into Entry48* {float +0x14, int +0x28}) + caller 0x720790
//      5) server.dll:0x206970 (void**, bool(*)(const void*, const void*)) + callers 0x201560, 0xb53e20
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. Plain std::sort<int*> (server.dll:0x230400, 0x22f940) ---
void ForceSortInts(int* pFirst, int* pLast) {
    std::sort(pFirst, pLast);
}

// --- 2. Entry16 (server.dll:0xbb0b20, 0xbb0d50) ---
struct SortPair16 {
    int32_t m_nFirst;   // +0x00
    int32_t m_nSecond;  // +0x04
    uint64_t m_ullData; // +0x08
};
static_assert(sizeof(SortPair16) == 0x10, "SortPair16 size");

struct SortPair16Less {
    bool operator()(const SortPair16& a, const SortPair16& b) const {
        return a.m_nFirst < b.m_nFirst || (a.m_nFirst == b.m_nFirst && a.m_nSecond < b.m_nSecond);
    }
};

void ForceSortPair16(SortPair16* pFirst, SortPair16* pLast) {
    std::sort(pFirst, pLast, SortPair16Less{});
}

// --- 3. Entry24 (server.dll:0x9d7040, client.dll:0x930010, caller 0x9d6150) ---
struct SortKeyed24 {
    uint32_t m_nKey;     // +0x00
    uint32_t m_nField04; // +0x04
    uint64_t m_ullData0; // +0x08
    uint64_t m_ullData1; // +0x10
};
static_assert(sizeof(SortKeyed24) == 0x18, "SortKeyed24 size");

struct SortKeyed24Less {
    bool operator()(const SortKeyed24& a, const SortKeyed24& b) const {
        return a.m_nKey < b.m_nKey;
    }
};

void ForceSortKeyed24(SortKeyed24* pFirst, SortKeyed24* pLast) {
    std::sort(pFirst, pLast, SortKeyed24Less{});
}

// --- 4. Index into Entry48 (server.dll:0x720f80, 0x720790) ---
struct SortRecord48 {
    uint64_t m_ullField00; // +0x00
    uint64_t m_ullField08; // +0x08
    uint32_t m_nField10;   // +0x10
    float m_flScore;       // +0x14
    uint64_t m_ullField18; // +0x18
    uint64_t m_ullField20; // +0x20
    int32_t m_nTieBreak;   // +0x28
    uint32_t m_nField2c;   // +0x2c
};
static_assert(offsetof(SortRecord48, m_flScore) == 0x14, "m_flScore");
static_assert(offsetof(SortRecord48, m_nTieBreak) == 0x28, "m_nTieBreak");
static_assert(sizeof(SortRecord48) == 0x30, "SortRecord48 size");

struct SortRecord48IndexLess {
    const SortRecord48* m_pRecords;

    bool operator()(int a, int b) const {
        if (m_pRecords[a].m_flScore == m_pRecords[b].m_flScore) {
            return m_pRecords[a].m_nTieBreak < m_pRecords[b].m_nTieBreak;
        }
        return m_pRecords[a].m_flScore < m_pRecords[b].m_flScore;
    }
};

void ForceSortRecord48Idx(int* pFirst, int* pLast, SortRecord48IndexLess pred) {
    std::sort(pFirst, pLast, pred);
}

// --- 5. void** with function pointer (server.dll:0x206970, 0x201560, 0xb53e20) ---
using VoidPtrLessFn = bool (*)(const void*, const void*);

void ForceSortVoidPtrs(void** pFirst, void** pLast, VoidPtrLessFn pfnLess) {
    std::sort(pFirst, pLast, pfnLess);
}
