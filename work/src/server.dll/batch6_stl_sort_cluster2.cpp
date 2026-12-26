// src: STL std::sort / std::_Guess_median_unchecked / std::_Sort_unchecked:
//      1) server.dll:0xa551b0 (uint64_t*, std::less<>) + callers 0xa509a0, 0xa53950
//      2) server.dll:0xa55310 (uint32_t*, std::less<>) + caller 0xa50dd0
//      3) server.dll:0x2092e0 (SortPtrObj*, a->m_pSub->m_nKey > b->m_pSub->m_nKey)
//      4) server.dll:0xa53650 (SortKeyVal16*, {uint32_t id; uint64_t key;})
// Canonical tier1 recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include (for 0xa5xxxx).
// Canonical game recipe:  14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include (for 0x2092e0).
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. Plain std::sort<uint64_t*> (server.dll:0xa551b0, 0xa509a0, 0xa53950) ---
void ForceSortUint64s(uint64_t* pFirst, uint64_t* pLast) {
    std::sort(pFirst, pLast);
}

// --- 2. Plain std::sort<uint32_t*> (server.dll:0xa55310, 0xa50dd0) ---
void ForceSortUint32s(uint32_t* pFirst, uint32_t* pLast) {
    std::sort(pFirst, pLast);
}

// --- 3. Pointer to struct with sub-pointer int key descending (server.dll:0x2092e0) ---
struct SortSubObj {
    void* m_pField00;
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    int32_t m_nPriority; // +0x20
};
static_assert(offsetof(SortSubObj, m_nPriority) == 0x20, "m_nPriority");

struct SortOuterObj {
    void* m_pField00;
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
    void* m_pField30;
    SortSubObj* m_pSub; // +0x38
};
static_assert(offsetof(SortOuterObj, m_pSub) == 0x38, "m_pSub");

struct SortOuterPriorityGreater {
    bool operator()(const SortOuterObj* a, const SortOuterObj* b) const {
        return a->m_pSub->m_nPriority > b->m_pSub->m_nPriority;
    }
};

void ForceSortOuterObjs(SortOuterObj** pFirst, SortOuterObj** pLast) {
    std::sort(pFirst, pLast, SortOuterPriorityGreater{});
}

// --- 4. {uint32_t; uint64_t;} sorted by uint64_t key (server.dll:0xa53650) ---
struct SortKeyVal16 {
    uint32_t m_nId;    // +0x00
    uint64_t m_ullKey; // +0x08
};
static_assert(offsetof(SortKeyVal16, m_ullKey) == 0x08, "m_ullKey");
static_assert(sizeof(SortKeyVal16) == 0x10, "SortKeyVal16 size");

struct SortKeyVal16Less {
    bool operator()(const SortKeyVal16& a, const SortKeyVal16& b) const {
        return a.m_ullKey < b.m_ullKey;
    }
};

void ForceSortKeyVal16(SortKeyVal16* pFirst, SortKeyVal16* pLast) {
    std::sort(pFirst, pLast, SortKeyVal16Less{});
}
