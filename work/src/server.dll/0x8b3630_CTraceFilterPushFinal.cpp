// src: RTTI (.?AVCTraceFilterPushFinal@@ in server.dll, COL off=0x0);
//      reads trace_filter_skip_two.h & server_entities.h read-only.
// Reconstructed Source 2 server CTraceFilterPushFinal method (1 RVA / 231 B):
//   ShouldHitEntity (0x8b3630, 231 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_trace_filter_push_final.h"

// server.dll:0x8b3630 (231 B)
bool CTraceFilterPushFinal::ShouldHitEntity(void* pEntity) {
    CBaseEntity* pEnt = static_cast<CBaseEntity*>(pEntity);
    if (pEnt->m_MoveType == 6) {
        if (TraceFilterPushFinalDetail::GetPrimaryPhysicsObject(pEnt) &&
            TraceFilterPushFinalDetail::GetPrimaryPhysicsObject(pEnt)->IsAsleep()) {
            return false;
        }
    }
    return TraceFilterPushFinalDetail::BaseTraceFilterShouldHitEntity(this, pEnt);
}
