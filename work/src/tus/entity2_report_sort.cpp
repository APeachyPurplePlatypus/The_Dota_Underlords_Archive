// src: server.dll:0xb1bad0, client.dll:0xa4a0d0 (caller server.dll:0xb2f46b str "Top-%u ")
// Source 2 entity2 Top-N entity report descending sort instantiation.

#include <algorithm>
#include "../../include/source2/entity2_report_sort.h"

void SortEntityReportEntries(EntityReportEntry_t* pFirst, EntityReportEntry_t* pLast) {
    std::sort(pFirst, pLast, EntityReportCountGreater());
}
