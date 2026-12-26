// src: RTTI (.?AVCDebugHistory@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_debug_history.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDebugHistory destructor (1 RVA / 96 B):
//   scalar_deleting_dtor (0x81b810, 96 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_debug_history.h"

// server.dll:0x81b810 (scalar deleting dtor, 96 B)
CDebugHistory::~CDebugHistory() {
    if ((m_pEntity->m_flags & 0x800u) == 0) {
        g_hDebugHistory = CBaseHandle();
    }
}
