#pragma once
// src: server.dll:0x1fcc00, client.dll:0x193740 (callers server.dll:0x192e1c, 0x1a13cf; str "Virtual item for %s", "priority")
// Source 2 event virtual item unlock priority sort instantiation (std::sort on CEventVirtualItemUnlock*).

#include <stddef.h>
#include <stdint.h>

struct CEventVirtualItemUnlock;

typedef bool (*EventVirtualItemPriorityLessFn)(CEventVirtualItemUnlock*, CEventVirtualItemUnlock*);

void SortEventVirtualItemUnlocks(
    CEventVirtualItemUnlock** ppFirst,
    CEventVirtualItemUnlock** ppLast,
    EventVirtualItemPriorityLessFn pfnLess);
