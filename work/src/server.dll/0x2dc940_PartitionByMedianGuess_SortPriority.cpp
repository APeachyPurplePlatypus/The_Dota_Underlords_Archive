// src: disasm (server.dll:0x2dc940 std::_Partition_by_median_guess_unchecked called by 0x2db560, sorting entries by virtual slot +0x18 !=)

#include <algorithm>
#include <stdint.h>

// src: guess - virtual interface queried at slot 3 (+0x18) for sort key comparison
class ISortPriorityObject {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int32_t GetSortKey() const = 0;
};

// src: guess - wrapper entry pointing to an ISortPriorityObject at +0x00
struct SortPriorityEntry {
    ISortPriorityObject* m_pObject;
};

// src: guess - comparator matching server.dll:0x2dc940 (uses != on slot +0x18 result)
struct SortPriorityNotEqual {
    bool operator()(const SortPriorityEntry* pA, const SortPriorityEntry* pB) const {
        int32_t nA = pA->m_pObject->GetSortKey();
        int32_t nB = pB->m_pObject->GetSortKey();
        if (nA > nB)
            return true;
        if (nA == nB)
            return false;
        return true;
    }
};

// src: guess - instantiates std::_Partition_by_median_guess_unchecked for SortPriorityEntry*
void SortPriorityEntries(SortPriorityEntry** pFirst, SortPriorityEntry** pLast) {
    std::sort(pFirst, pLast, SortPriorityNotEqual());
}
