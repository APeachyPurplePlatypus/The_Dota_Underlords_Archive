// src: RTTI (.?AVCNavConnectionBlockerMgr@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CNavConnectionBlockerMgr engine methods (1 RVA / 71 B):
//   Clear (0xa09a20, 71 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_connection_blocker.h"

// server.dll:0xa09a20 (71 B)
void CNavConnectionBlockerMgr::Clear() {
    m_Blockers.m_Size = 0;
    if ((m_Blockers.m_Memory.m_nGrowSize & 0xC0000000) == 0) {
        if (m_Blockers.m_Memory.m_pMemory) {
            g_pMemAlloc->Free(m_Blockers.m_Memory.m_pMemory);
            m_Blockers.m_Memory.m_pMemory = nullptr;
        }
        m_Blockers.m_Memory.m_nAllocationCount = 0;
    }
}
