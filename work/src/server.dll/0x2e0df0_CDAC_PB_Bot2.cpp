// src: RTTI (.?AVCDAC_PB_Bot2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_pb_bot2.h);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h and tier1_containers.h read-only.
// Reconstructed Source 2 server CDAC_PB_Bot2 method (1 RVA / 92 B):
//   ClearBoardCache (0x2e0df0, 92 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_pb_bot2.h"

// server.dll:0x2e0df0 (92 B)
void CDAC_PB_Bot2::ClearBoardCache() {
    m_pLowestPLUnit = nullptr;
    m_vecKnights.m_Size = 0;
    if ((static_cast<uint32_t>(m_vecKnights.m_Memory.m_nGrowSize) & 0xC0000000u) == 0) {
        if (m_vecKnights.m_Memory.m_pMemory) {
            g_pMemAlloc->Free(m_vecKnights.m_Memory.m_pMemory);
            m_vecKnights.m_Memory.m_pMemory = nullptr;
        }
        m_vecKnights.m_Memory.m_nAllocationCount = 0;
    }
}
