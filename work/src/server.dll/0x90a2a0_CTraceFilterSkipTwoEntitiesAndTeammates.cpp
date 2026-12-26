// src: RTTI (.?AVCTraceFilterSkipTwoEntitiesAndTeammates@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x90a2a0 via work/include/source2/server_trace_filter_teammates.h);
//      reads server_entities.h and trace_filter_skip_two.h read-only.
// Reconstructed Source 2 server CTraceFilterSkipTwoEntitiesAndTeammates filter method (1 RVA / 90 B):
//   ShouldHitEntity (0x90a2a0, 90 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trace_filter_teammates.h"

// server.dll:0x90a2a0 (90 B)
bool CTraceFilterSkipTwoEntitiesAndTeammates::ShouldHitEntity(void* pEnt) {
    CBaseEntity* pEntity = static_cast<CBaseEntity*>(pEnt);
    CBaseEntity* pPassEnt = static_cast<CBaseEntity*>(m_pPassEnt);
    if (!pPassEnt || pPassEnt->m_iTeamNum == pEntity->m_iTeamNum) {
        return false;
    }
    if (!Server_TeammateFilterCheckPassEntity(pEntity, static_cast<CBaseEntity*>(m_pPassEnt2))) {
        return false;
    }
    return Server_TeammateFilterBaseShouldHit(this, pEntity);
}
