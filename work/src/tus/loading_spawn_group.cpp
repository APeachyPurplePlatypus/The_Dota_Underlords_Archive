// src: RTTI (.?AVCLoadingSpawnGroup@@);
//      disasm server.dll:0x743020 (77 B) / 0x7430f0 (47 B), client.dll:0x702210 / 0x7022e0.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <string.h>
#include "source2/loading_spawn_group.h"

void CLoadingSpawnGroup::SetMapAndLandmark(const char* pszMap, const char* pszLandmark) {
    m_sMapName = pszMap;
    m_sLandmarkName = pszLandmark;
}

bool CLoadingSpawnGroup::IsEmpty() {
    if (m_State.GetCount() > 0) {
        const char* p = m_sMapName.m_pString;
        if (!p || static_cast<int>(strlen(p)) == 0) {
            return true;
        }
    }
    return false;
}
