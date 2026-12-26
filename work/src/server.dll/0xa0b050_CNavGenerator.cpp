// src: RTTI (.?AVCNavGenerator@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!Plat_FloatTime;
//      schema (work/schemas/server.dll.json via work/include/source2/server_navgen.h)
// Reconstructed Source 2 server CNavGenerator methods (2 RVAs / 136 B):
//   Reset (0xa0b050, 74 B), BeginGeneration (0xa0c720, 62 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_navgen.h"

// server.dll:0xa0b050 (74 B, slot 11)
void CNavGenerator::Reset() {
    m_nState = 0;
    m_bActive = false;
    m_pGridData = nullptr;
    ClearDerivedData();
    g_pMemAlloc->Free(m_pWorkBuffer);
    m_pWorkBuffer = nullptr;
}

// server.dll:0xa0c720 (62 B, slot 3)
void CNavGenerator::BeginGeneration(bool bFlag) {
    m_nGenMode40 = 2;
    g_flNavGenProgress = 0.0f;
    m_nState = 4;
    m_bActive = bFlag;
    m_flStartTime = static_cast<float>(Plat_FloatTime());
}
