// src: RTTI (.?AVCAnchorList@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads entity_common.h & tier1/utlmemory.h read-only.
// Reconstructed Source 2 server CAnchorList method (1 RVA / 71 B):
//   LevelShutdownPostEntity (0x3e5510, 71 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_anchor_list.h"

// server.dll:0x3e5510 (71 B)
void CAnchorList::LevelShutdownPostEntity() {
    m_vecAnchors.m_Size = 0;
    if ((m_vecAnchors.m_Memory.m_nGrowSize & 0xc0000000) == 0) {
        if (m_vecAnchors.m_Memory.m_pMemory) {
            g_pMemAlloc->Free(m_vecAnchors.m_Memory.m_pMemory);
            m_vecAnchors.m_Memory.m_pMemory = nullptr;
        }
        m_vecAnchors.m_Memory.m_nAllocationCount = 0;
    }
}
