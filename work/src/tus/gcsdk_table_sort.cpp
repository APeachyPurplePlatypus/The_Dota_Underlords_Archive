// src: server.dll:0xb4d160, 0xb4d2b0, 0xb4d810, 0xb4daf0; client.dll:0xa9cab0, 0xa9cc00, 0xa9d160, 0xa9d440
// Source 2 GCSDK table row std::stable_sort instantiation.

#include <algorithm>
#include "../../include/source2/gcsdk_table_sort.h"

namespace GCSDK {

void SortTableRows(CTableRow** ppFirst, CTableRow** ppLast, CTableRowSortPredicate pred) {
    std::stable_sort(ppFirst, ppLast, pred);
}

} // namespace GCSDK
