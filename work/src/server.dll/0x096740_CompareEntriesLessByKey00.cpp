// src: disasm (server.dll:0x096740, virtual MI comparator at +0x10 vtable+0x00)
#include <stdint.h>

class IComparableItem00 {
public:
    virtual int GetSortKey00() const = 0;
};

struct SortEntry00 {
    uintptr_t m_vtable;
    uintptr_t m_baseOffset;
};

// src: guess - less-than comparator on MI interface vtable+0x00 integer key
int CompareEntriesLessByKey00(const SortEntry00* const* ppA, const SortEntry00* const* ppB) {
    const IComparableItem00* pA = reinterpret_cast<const IComparableItem00*>(
        reinterpret_cast<const uint8_t*>(*ppA) + 0x10);
    int nA = pA->GetSortKey00();
    const IComparableItem00* pB = reinterpret_cast<const IComparableItem00*>(
        reinterpret_cast<const uint8_t*>(*ppB) + 0x10);
    int nB = pB->GetSortKey00();
    return nA < nB;
}
