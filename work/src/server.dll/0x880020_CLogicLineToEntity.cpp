// src: RTTI (.?AVCLogicLineToEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_line.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLogicLineToEntity methods (1 RVA / 245 B):
//   Spawn (0x880020, 245 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_line.h"

namespace {
inline float LogicLine_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

inline const char* LogicLine_GetClassname(CBaseEntity* pEnt) {
    const char* pszClass = pEnt->m_pEntity->m_designerName;
    return pszClass ? pszClass : "";
}
} // namespace

// server.dll:0x880020 (245 B)
void CLogicLineToEntity::Spawn(CLogicLineKeyValues* pKV) {
    if (pKV->HasKey(0xB20E433Du)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", LogicLine_GetClassname(this));
        pKV->RemoveKey(0xB20E433Du);
    }
    if (pKV->HasKey(0x158DE25Fu)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", LogicLine_GetClassname(this));
        pKV->RemoveKey(0x158DE25Fu);
    }
    Server_LogicLineBaseSpawn(this, pKV);
    SetNextThink(LogicLine_GetCurTime() + 0.01f, nullptr);
}
