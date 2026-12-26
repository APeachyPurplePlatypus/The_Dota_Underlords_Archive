// src: RTTI (.?AVCTraceFilterGroundEntities@@ in server.dll, COL off=0x0);
//      str ("prop_door", "prop_door_rotating", "prop_door_rotating_physics", "func_breakable");
//      reads server_entities.h & trace_filter_skip_two.h read-only.
// Reconstructed Source 2 server CTraceFilterGroundEntities method (1 RVA / 135 B):
//   ShouldHitEntity (0x9dd1e0, 135 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_trace_filter_ground_entities.h"

// server.dll:0x9dd1e0 (135 B)
bool CTraceFilterGroundEntities::ShouldHitEntity(CBaseEntity* pEntity) {
    if (pEntity) {
        if (TraceFilterGroundDetail::EntityClassMatches(pEntity->m_pEntity, "prop_door") ||
            TraceFilterGroundDetail::EntityClassMatches(pEntity->m_pEntity, "prop_door_rotating") ||
            TraceFilterGroundDetail::EntityClassMatches(pEntity->m_pEntity, "prop_door_rotating_physics") ||
            TraceFilterGroundDetail::EntityClassMatches(pEntity->m_pEntity, "func_breakable")) {
            return false;
        }
    }
    return TraceFilterGroundDetail::WalkableFilterShouldHitEntity(this, pEntity);
}
