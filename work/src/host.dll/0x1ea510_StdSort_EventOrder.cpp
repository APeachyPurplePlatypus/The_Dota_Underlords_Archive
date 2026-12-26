// src: host.dll:0x1ea510 (std::_Sort_unchecked<EventSortEntry*, ...>, 976 B)
// src: host.dll:0x1eadd0 (std::_Partition_by_median_guess_unchecked, 577 B)
// src: host.dll:0x1eb4a0..0x1eb766 (std::_Guess_median_unchecked, 710 B coalesced)
// 3-DLL shared (host.dll, server.dll, client.dll) — GameSystem event sort comparator.

#include <stdint.h>
#include <algorithm>

struct EventSortEntry {
    void* m_pObject;
    int32_t m_nPriority;
    int32_t m_nOrder;
};

static_assert(sizeof(EventSortEntry) == 16, "size mismatch");

void SortEventEntries(EventSortEntry* pFirst, EventSortEntry* pLast) {
    std::sort(pFirst, pLast, [](const EventSortEntry& a, const EventSortEntry& b) {
        if (a.m_nPriority != b.m_nPriority)
            return a.m_nPriority > b.m_nPriority;
        return a.m_nOrder < b.m_nOrder;
    });
}
