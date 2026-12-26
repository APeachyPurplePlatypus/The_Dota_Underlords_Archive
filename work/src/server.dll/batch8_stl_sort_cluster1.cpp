// src: STL std::sort instantiations discovered via NINTHER_40 scan on server.dll:
//      1) server.dll:0xa53af0 + 0xa511e0 - 16-byte struct, bool(*)(const T&, const T&)
//      2) server.dll:0xa53f10 + 0xa515c0 - uint16_t index, _Ref_fn of struct holding IComp* at +0x38 (vtable +0x10)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. server.dll:0xa53af0 & 0xa511e0 ---
struct SortItem16 {
    uint64_t m_ullA;
    uint64_t m_ullB;
};
static_assert(sizeof(SortItem16) == 0x10, "SortItem16 size");

typedef bool (*SortItem16LessFn)(const SortItem16&, const SortItem16&);

void ForceSortItem16(SortItem16* pFirst, SortItem16* pLast, SortItem16LessFn pfnLess) {
    std::sort(pFirst, pLast, pfnLess);
}

// --- 2. server.dll:0xa53f10 & 0xa515c0 ---
class IU16IndexLess {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool Less(const uint16_t& a, const uint16_t& b) const = 0; // vtable +0x10
};

struct SortU16IndexPred {
    uint64_t m_ullFields[7]; // +0x00..+0x37
    IU16IndexLess* m_pComp;  // +0x38

    bool operator()(uint16_t a, uint16_t b) const {
        if (!m_pComp) {
            return false;
        }
        return m_pComp->Less(a, b);
    }
};
static_assert(offsetof(SortU16IndexPred, m_pComp) == 0x38, "m_pComp");

void ForceSortU16Indices(uint16_t* pFirst, uint16_t* pLast, const SortU16IndexPred& pred) {
    std::sort(pFirst, pLast, pred);
}
