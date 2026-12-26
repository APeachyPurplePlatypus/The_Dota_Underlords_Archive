// src: RTTI .?AVCNavVolumeBreadthFirstSearch@@ (vtable server.dll:0xe6a220 slot 5). Runs the search if needed, then
//      calls the std::function argument for every found area.
#include "source2/server_nav_volume_bfs.h"

// server.dll:0xa55fa0 (168 B)
void CNavVolumeBreadthFirstSearch::ForAllAreas(std::function<void(CNavArea&)> func) {
    if (!m_bSearched) {
        PerformSearch();
        m_bSearched = true;
    }
    unsigned int nCount = m_FoundAreas.Count();
    for (int i = 0; i != nCount; ++i) {
        CNavArea* pArea = static_cast<CNavArea*>(m_FoundAreas[i]);
        if (pArea) {
            func(*pArea);
        }
    }
}
