// src: RTTI (.?AVCNavVolumeBreadthFirstSearch@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_nav_volume_bfs.h);
//      imp (vstdlib.dll!RandomInt);
//      reads client_entities.h & tier1_containers.h read-only.
// Reconstructed Source 2 server CNavVolumeBreadthFirstSearch engine methods (2 RVAs / 142 B):
//   GetRandomFoundArea (0xa55f00, 73 B), GetFoundAreas (0xa55f50, 69 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_volume_bfs.h"

// server.dll:0xa55f00 (73 B)
void* CNavVolumeBreadthFirstSearch::GetRandomFoundArea() {
    if (!m_bSearched) {
        PerformSearch();
        m_bSearched = true;
    }
    int32_t nCount = m_FoundAreas.m_Size;
    if (nCount != 0) {
        int32_t nIdx = RandomInt(0, nCount - 1);
        return m_FoundAreas.m_Memory.m_pMemory[nIdx];
    }
    return nullptr;
}

// server.dll:0xa55f50 (69 B)
CUtlVector<void*>* CNavVolumeBreadthFirstSearch::GetFoundAreas() {
    if (m_nDebugLevel >= 2) {
        DebugDraw(10.0f);
    }
    if (!m_bSearched) {
        PerformSearch();
        m_bSearched = true;
    }
    if (m_FoundAreas.m_Size != 0) {
        return &m_FoundAreas;
    }
    return nullptr;
}
