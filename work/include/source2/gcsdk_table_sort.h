#pragma once
// src: server.dll:0xb4d160, 0xb4d2b0, 0xb4d810, 0xb4daf0; client.dll:0xa9cab0, 0xa9cc00, 0xa9d160, 0xa9d440
// Source 2 GCSDK console/query table row stable-sort instantiation (callers server.dll:0xb4dc8f, 0xb5089b; str "%*s ", "%02u/%02u/%04u").

#include <stddef.h>
#include <stdint.h>

namespace GCSDK {

struct CTableRow;

struct CTableRowSortPredicate {
    bool m_bDescending;
    int m_nColumn;
    int m_eColType;
    int m_nFlags;

    bool operator()(const CTableRow* pA, const CTableRow* pB) const;
};
static_assert(sizeof(CTableRowSortPredicate) == 0x10, "CTableRowSortPredicate size");

void SortTableRows(CTableRow** ppFirst, CTableRow** ppLast, CTableRowSortPredicate pred);

} // namespace GCSDK
