// src: RTTI (.?AVCPushBlockerEnum@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x8b46f0 via work/include/source2/server_push_blocker_enum.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPushBlockerEnum enumerator method (1 RVA / 57 B):
//   EnumElement (0x8b46f0, 57 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_push_blocker_enum.h"

// server.dll:0x8b46f0 (57 B)
bool CPushBlockerEnum::EnumElement(void* pHandle) {
    CBaseEntity* pEntity = Server_PushBlockerGetCandidate(this, pHandle);
    if (!pEntity) {
        return false;
    }
    pEntity->m_nPushEnumCount = g_nPushBlockerEnumCount;
    Server_PushBlockerAddEntity(m_pPusher, pEntity);
    return true;
}
