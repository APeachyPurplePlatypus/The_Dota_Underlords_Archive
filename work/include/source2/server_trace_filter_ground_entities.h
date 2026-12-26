#pragma once
// src: RTTI (.?AVCTraceFilterGroundEntities@@ in server.dll, COL off=0x0);
//      str ("prop_door", "prop_door_rotating", "prop_door_rotating_physics", "func_breakable");
//      reads server_entities.h & trace_filter_skip_two.h read-only.
// Standalone Source 2 server CTraceFilterGroundEntities header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"
#include "trace_filter_skip_two.h"

namespace TraceFilterGroundDetail {

bool EntityClassMatches(CEntityIdentity* pIdentity, const char* pszClassname);         // src: server.dll:0xb152f0
bool WalkableFilterShouldHitEntity(CTraceFilterSimple* pSelf, CBaseEntity* pEntity);   // src: server.dll:0xa010f0

} // namespace TraceFilterGroundDetail

// ---- CTraceFilterGroundEntities (inherits frozen CTraceFilterSimple sizeof 0x40) ----
class CTraceFilterGroundEntities : public CTraceFilterSimple {
public:
    bool ShouldHitEntity(CBaseEntity* pEntity); // server.dll:0x9dd1e0 (135 B)
};
