// src: server.dll:0x74feb0 / client.dll:0x70dd20 (CTraceFilterSkipTwoEntities::ShouldHitEntity, 64 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/trace_filter_skip_two.h"

bool CTraceFilterSkipTwoEntities::ShouldHitEntity(void* pEnt) {
    if (!PassServerEntityFilter(pEnt, m_pPassEnt2)) {
        return false;
    }
    return CTraceFilterSimple::ShouldHitEntity(pEnt);
}
