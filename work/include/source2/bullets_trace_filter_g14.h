#pragma once
// src: RTTI (.?AVCBulletsTraceFilter@@ in server.dll & client.dll);
//      disasm server.dll:0x3c6e20 / client.dll:0x286ad0 (157 B x2, CBulletsTraceFilter::??_G, exact-refs);
//      reads frozen source2/server_trace_filter_against_entity_list.h read-only.
// Canonical Source 2 CBulletsTraceFilter header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/server_trace_filter_against_entity_list.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090, client.dll:0xacbeb0

class CBulletsTraceFilter : public CTraceFilter {
public:
    CBulletsTraceFilter();

    void* m_pPassEntity;  // +0x30
    uint64_t m_nBulletFlags; // +0x38
    TraceFilterEntityListDetail::CTraceEntityListVector<void*> m_vecIgnoreEntities; // +0x40..+0x58
};
static_assert(offsetof(CBulletsTraceFilter, m_vecIgnoreEntities) == 0x40, "CBulletsTraceFilter::m_vecIgnoreEntities");
static_assert(sizeof(CBulletsTraceFilter) == 0x58, "CBulletsTraceFilter size");
