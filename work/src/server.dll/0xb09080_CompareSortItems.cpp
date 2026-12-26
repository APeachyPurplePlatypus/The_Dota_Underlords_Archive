// src: disasm (server.dll:0xb09080, 108 B)
#include <cstdint>

struct CSortItem_b09080 {
    float GetSortKey() const;
};

bool CompareSortItems_b09080(const CSortItem_b09080* const& pA, const CSortItem_b09080* const& pB) {
    float flA = pA->GetSortKey();
    float flB = pB->GetSortKey();
    if (flA < flB) {
        return true;
    }
    if (flA > flB) {
        return false;
    }
    return pA < pB;
}
