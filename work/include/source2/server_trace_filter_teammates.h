#pragma once
// src: RTTI (.?AVCTraceFilterSkipTwoEntitiesAndTeammates@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x90a2a0);
//      reads server_entities.h and trace_filter_skip_two.h read-only.
// Standalone Source 2 server CTraceFilterSkipTwoEntitiesAndTeammates header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "trace_filter_skip_two.h"

class CTraceFilterSkipTwoEntitiesAndTeammates;

bool Server_TeammateFilterCheckPassEntity(CBaseEntity* pEntity, CBaseEntity* pPassEnt2);                  // src: server.dll:0x74f840
bool Server_TeammateFilterBaseShouldHit(CTraceFilterSkipTwoEntitiesAndTeammates* pSelf, CBaseEntity* pE); // src: server.dll:0x74fd10

// ---- CTraceFilterSkipTwoEntitiesAndTeammates (server.dll trace filter, base CTraceFilterSkipTwoEntities) ----
class CTraceFilterSkipTwoEntitiesAndTeammates : public CTraceFilterSkipTwoEntities {
public:
    virtual bool ShouldHitEntity(void* pEnt) override; // server.dll:0x90a2a0 (90 B)
};
static_assert(sizeof(CTraceFilterSkipTwoEntitiesAndTeammates) == 0x48, "CTraceFilterSkipTwoEntitiesAndTeammates size");
