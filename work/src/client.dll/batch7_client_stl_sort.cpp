// src: STL std::sort instantiations discovered via NINTHER_40 scan on client.dll:
//      1) client.dll:0x837a80 (+ caller 0x836d30) - int32_t* asc
//      2) client.dll:0x0ed100 (+ caller 0x0ecf70) - SortPair8KeySecond {int32; int32 key;} desc
//      3) client.dll:0x2492f0 (+ caller 0x249090) - SortObj1C08* (+0x1c int32, +0x08 int32) asc
//      4) client.dll:0x6b8400 (+ caller 0x6b66d0) - SortObjFlagB2A* (bool +0xb2a true first)
//      5) client.dll:0x7e9bb0 (+ caller 0x7e96b0) - SortEntry24Key10 (int32 +0x10) asc
//      6) client.dll:0x7ea070 (+ caller 0x7e9290) - SortObj54* (int32 +0x54 >=)
//      7) client.dll:0xbc6980 (+ caller 0xbc6cb0) - SortEntry24U64Key08 (uint64 +0x08) desc [tier1]
// Canonical game recipe:  14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
// Canonical tier1 recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include (for 0xbc6980/0xbc6cb0)
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. client.dll:0x837a80 (+ 0x836d30) ---
void ForceSortInt32s(int32_t* pFirst, int32_t* pLast) {
    std::sort(pFirst, pLast);
}

// --- 2. client.dll:0x0ed100 (+ 0x0ecf70) ---
struct SortPair8KeySecond {
    int32_t m_nValue; // +0x00
    int32_t m_nKey;   // +0x04
};
static_assert(sizeof(SortPair8KeySecond) == 0x08, "SortPair8KeySecond size");

struct SortPair8KeySecondGreater {
    bool operator()(const SortPair8KeySecond& a, const SortPair8KeySecond& b) const {
        return a.m_nKey > b.m_nKey;
    }
};

void ForceSortPair8KeySecond(SortPair8KeySecond* pFirst, SortPair8KeySecond* pLast) {
    std::sort(pFirst, pLast, SortPair8KeySecondGreater{});
}

// --- 3. client.dll:0x2492f0 (+ 0x249090) ---
struct SortObj1C08 {
    uint64_t m_ullField00;
    int32_t m_nSecondary; // +0x08
    int32_t m_nField0C;
    uint64_t m_ullField10;
    int32_t m_nField18;
    int32_t m_nPrimary;   // +0x1c
};
static_assert(offsetof(SortObj1C08, m_nSecondary) == 0x08, "m_nSecondary");
static_assert(offsetof(SortObj1C08, m_nPrimary) == 0x1c, "m_nPrimary");

struct SortObj1C08Less {
    bool operator()(const SortObj1C08* a, const SortObj1C08* b) const {
        if (a->m_nPrimary == b->m_nPrimary) {
            return a->m_nSecondary < b->m_nSecondary;
        }
        return a->m_nPrimary < b->m_nPrimary;
    }
};

void ForceSortObj1C08(SortObj1C08** pFirst, SortObj1C08** pLast) {
    std::sort(pFirst, pLast, SortObj1C08Less{});
}

// --- 4. client.dll:0x6b8400 (+ 0x6b66d0) ---
struct SortObjFlagB2A {
    uint64_t m_ullFields[357]; // +0x000..+0xb27
    uint16_t m_usFieldB28;     // +0xb28
    bool m_bPriorityFlag;      // +0xb2a
};
static_assert(offsetof(SortObjFlagB2A, m_bPriorityFlag) == 0xb2a, "m_bPriorityFlag");

struct SortObjFlagB2AGreater {
    bool operator()(const SortObjFlagB2A* a, const SortObjFlagB2A* b) const {
        return a->m_bPriorityFlag && !b->m_bPriorityFlag;
    }
};

void ForceSortObjFlagB2A(SortObjFlagB2A** pFirst, SortObjFlagB2A** pLast) {
    std::sort(pFirst, pLast, SortObjFlagB2AGreater{});
}

// --- 5. client.dll:0x7e9bb0 (+ 0x7e96b0) ---
struct SortEntry24Key10 {
    uint64_t m_ullData0; // +0x00
    uint64_t m_ullData1; // +0x08
    int32_t m_nKey;      // +0x10
    int32_t m_nTail;     // +0x14
};
static_assert(sizeof(SortEntry24Key10) == 0x18, "SortEntry24Key10 size");
static_assert(offsetof(SortEntry24Key10, m_nKey) == 0x10, "m_nKey");

struct SortEntry24Key10Less {
    bool operator()(const SortEntry24Key10& a, const SortEntry24Key10& b) const {
        return a.m_nKey < b.m_nKey;
    }
};

void ForceSortEntry24Key10(SortEntry24Key10* pFirst, SortEntry24Key10* pLast) {
    std::sort(pFirst, pLast, SortEntry24Key10Less{});
}

// --- 6. client.dll:0x7ea070 (+ 0x7e9290) ---
// Shipped binary compares (a->m_nOrder >= b->m_nOrder).
struct SortObj54 {
    uint64_t m_ullFields[10]; // +0x00..+0x4f
    int32_t m_nField50;       // +0x50
    int32_t m_nOrder;         // +0x54
};
static_assert(offsetof(SortObj54, m_nOrder) == 0x54, "m_nOrder");

struct SortObj54GreaterEqual {
    bool operator()(const SortObj54* a, const SortObj54* b) const {
        return a->m_nOrder >= b->m_nOrder;
    }
};

void ForceSortObj54(SortObj54** pFirst, SortObj54** pLast) {
    std::sort(pFirst, pLast, SortObj54GreaterEqual{});
}

// --- 7. client.dll:0xbc6980 (+ 0xbc6cb0) [tier1] ---
struct SortEntry24U64Key08 {
    uint64_t m_ullData0; // +0x00
    uint64_t m_ullKey;   // +0x08
    uint64_t m_ullData2; // +0x10
};
static_assert(sizeof(SortEntry24U64Key08) == 0x18, "SortEntry24U64Key08 size");
static_assert(offsetof(SortEntry24U64Key08, m_ullKey) == 0x08, "m_ullKey");

struct SortEntry24U64Key08Greater {
    bool operator()(const SortEntry24U64Key08& a, const SortEntry24U64Key08& b) const {
        return a.m_ullKey > b.m_ullKey;
    }
};

void ForceSortEntry24U64Key08(SortEntry24U64Key08* pFirst, SortEntry24U64Key08* pLast) {
    std::sort(pFirst, pLast, SortEntry24U64Key08Greater{});
}
