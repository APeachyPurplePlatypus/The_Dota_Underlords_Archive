// src: STL std::sort / std::_Guess_median_unchecked / std::_Med3_unchecked / std::_Partition_by_median_guess_unchecked:
//      1) host.dll:0x1eb020 (x3 twin w/ server.dll:0x3db510, client.dll:0x297ae0) - uint16_t index, vtable +0x30 priority desc
//      2) server.dll:0x37f880 (384 B) & 0x37cb80 (1,267 B) - int index, bool active + (int+float) score desc
//      3) server.dll:0x37fa00 & 0x37d260 (1,610 B) - ptr array, tier float vector stat asc
//      4) server.dll:0x37fc00 & 0x37ddf0 (1,185 B) - ptr array, unit sell/gold value desc
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. host.dll:0x1eb020 (x3 twin: host / server / client) ---
class ISortablePriorityItem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual int GetPriority() const = 0; // vtable +0x30
};

struct PriorityItemEntry {
    ISortablePriorityItem* m_pItem;
    uint64_t m_ullMeta;
};
static_assert(sizeof(PriorityItemEntry) == 0x10, "PriorityItemEntry size");

struct PriorityItemIndexGreater {
    void* m_pContext;
    const PriorityItemEntry* m_pItems;

    bool operator()(uint16_t a, uint16_t b) const {
        return m_pItems[a].m_pItem->GetPriority() > m_pItems[b].m_pItem->GetPriority();
    }
};

void ForceSortPriorityItemIndices(uint16_t* pFirst, uint16_t* pLast, void* pCtx, const PriorityItemEntry* pItems) {
    PriorityItemIndexGreater pred{pCtx, pItems};
    std::sort(pFirst, pLast, pred);
}

// --- 2. server.dll:0x37f880 & 0x37cb80 ---
struct SortActiveUnitData {
    uint64_t m_ullFields[29]; // +0x00..+0xe7
    int32_t m_nBaseValue;     // +0xe8
    int32_t m_nFieldEC;       // +0xec
    uint64_t m_ullFieldF0;    // +0xf0
    bool m_bActive;           // +0xf8
    uint32_t m_nFieldFC;      // +0xfc
    float m_flBonus;          // +0x100
};
static_assert(offsetof(SortActiveUnitData, m_nBaseValue) == 0xe8, "m_nBaseValue");
static_assert(offsetof(SortActiveUnitData, m_bActive) == 0xf8, "m_bActive");
static_assert(offsetof(SortActiveUnitData, m_flBonus) == 0x100, "m_flBonus");

struct SortActiveUnitEntry {
    const SortActiveUnitData* m_pUnit;
    uint64_t m_ullMeta;
};
static_assert(sizeof(SortActiveUnitEntry) == 0x10, "SortActiveUnitEntry size");

struct SortActiveUnitIndexGreater {
    void* m_pContext;
    const SortActiveUnitEntry* m_pEntries;

    bool operator()(int a, int b) const {
        const SortActiveUnitData* pA = m_pEntries[a].m_pUnit;
        const SortActiveUnitData* pB = m_pEntries[b].m_pUnit;
        if (pA->m_bActive && !pB->m_bActive) {
            return true;
        }
        if (!pA->m_bActive && pB->m_bActive) {
            return false;
        }
        float flA = static_cast<float>(pA->m_nBaseValue) + pA->m_flBonus;
        float flB = static_cast<float>(pB->m_nBaseValue) + pB->m_flBonus;
        return flA > flB;
    }
};

void ForceSortActiveUnitIndices(int* pFirst, int* pLast, void* pCtx, const SortActiveUnitEntry* pEntries) {
    SortActiveUnitIndexGreater pred{pCtx, pEntries};
    std::sort(pFirst, pLast, pred);
}

// --- 3 & 4. server.dll:0x37fa00/0x37d260 & 0x37fc00/0x37ddf0 ---
struct SortUnitDef {
    uint64_t m_ullHead[3];       // +0x00..+0x17
    int32_t m_nBaseCost;         // +0x18
    int32_t m_nField1C;          // +0x1c
    uint64_t m_ullMid[38];       // +0x20..+0x14f
    int32_t m_nTierStatCount;    // +0x150
    int32_t m_nTierStatAlloc;    // +0x154
    const float* m_pTierStats;   // +0x158
    uint64_t m_ullMid2[7];       // +0x160..+0x197
    int32_t m_nOverrideCost;     // +0x198
};
static_assert(offsetof(SortUnitDef, m_nBaseCost) == 0x18, "m_nBaseCost");
static_assert(offsetof(SortUnitDef, m_nTierStatCount) == 0x150, "m_nTierStatCount");
static_assert(offsetof(SortUnitDef, m_pTierStats) == 0x158, "m_pTierStats");
static_assert(offsetof(SortUnitDef, m_nOverrideCost) == 0x198, "m_nOverrideCost");

struct SortUnitInstance {
    uint64_t m_ullField00;
    int32_t m_nField08;
    int32_t m_nLevel;            // +0x0c
    uint64_t m_ullMid[6];        // +0x10..+0x3f
    const SortUnitDef* m_pDef;   // +0x40
};
static_assert(offsetof(SortUnitInstance, m_nLevel) == 0x0c, "m_nLevel");
static_assert(offsetof(SortUnitInstance, m_pDef) == 0x40, "m_pDef");

static inline float GetUnitTierStat(const SortUnitInstance* pUnit) {
    const SortUnitDef* pDef = pUnit->m_pDef;
    if (pDef->m_nTierStatCount == 0) {
        return 0.0f;
    }
    int idx = pUnit->m_nLevel - 1;
    if (idx >= pDef->m_nTierStatCount) {
        idx = pDef->m_nTierStatCount - 1;
    }
    if (idx < 0) {
        idx = 0;
    }
    return pDef->m_pTierStats[idx];
}

struct SortUnitTierStatLess {
    bool operator()(const SortUnitInstance* a, const SortUnitInstance* b) const {
        return GetUnitTierStat(a) < GetUnitTierStat(b);
    }
};

static inline int GetUnitSellValue(const SortUnitInstance* pUnit) {
    const SortUnitDef* pDef = pUnit->m_pDef;
    if (pDef->m_nOverrideCost != 0) {
        return pDef->m_nOverrideCost;
    }
    int nCost = pDef->m_nBaseCost;
    if (pUnit->m_nLevel >= 3) {
        nCost += 4;
    } else if (pUnit->m_nLevel == 2) {
        nCost += 2;
    }
    return nCost;
}

struct SortUnitSellValueGreater {
    bool operator()(const SortUnitInstance* a, const SortUnitInstance* b) const {
        return GetUnitSellValue(a) > GetUnitSellValue(b);
    }
};

void ForceSortUnitsByTierAndSell(SortUnitInstance** pFirst, SortUnitInstance** pLast) {
    std::sort(pFirst, pLast, SortUnitTierStatLess{});
    std::sort(pFirst, pLast, SortUnitSellValueGreater{});
}
