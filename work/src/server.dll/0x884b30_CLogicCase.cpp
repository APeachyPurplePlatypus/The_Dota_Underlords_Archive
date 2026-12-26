// src: RTTI (.?AVCLogicCase@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_case.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLogicCase method (1 RVA / 187 B):
//   Spawn (0x884b30, 187 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_case.h"

// server.dll:0x884b30 (187 B)
void CLogicCase::Spawn(CEntityKeyValues* pKV) {
    if (Server_LogicCaseKVHasKey(pKV, 0xB20E433Du)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_LogicCaseKVRemoveKey(pKV, 0xB20E433Du);
    }
    if (Server_LogicCaseKVHasKey(pKV, 0x158DE25Fu)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_LogicCaseKVRemoveKey(pKV, 0x158DE25Fu);
    }
    Server_LogicCaseBaseSpawn(this, pKV);
    m_nLastShuffleCase = -1;
}
