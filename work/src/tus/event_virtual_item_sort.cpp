// src: server.dll:0x1fcc00, client.dll:0x193740 (callers server.dll:0x192e1c, 0x1a13cf; str "Virtual item for %s", "priority")
// Source 2 event virtual item unlock priority std::sort instantiation.

#include <algorithm>
#include "../../include/source2/event_virtual_item_sort.h"

void SortEventVirtualItemUnlocks(
    CEventVirtualItemUnlock** ppFirst,
    CEventVirtualItemUnlock** ppLast,
    EventVirtualItemPriorityLessFn pfnLess) {
    std::sort(ppFirst, ppLast, pfnLess);
}
