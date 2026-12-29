// src: RTTI (.?AVCNavMesh@@ vtable slot 31, server.dll:0xbab760, 640 B)
// src: guess - notify editor, prune invalid connections on valid areas, notify listener of invalid areas
// Area: engine | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include

#include "source2/navlib_volumes.h"

void CNavMesh::RemoveInvalidAreas() {
    if (m_pNavEditor) {
        m_pNavEditor->RemoveInvalidAreas();
    }

    CUtlVectorFixedGrowable<CNavArea*, 512> vecInvalidAreas;
    for (CNavArea* pArea : m_areas) {
        if (!pArea) {
            continue;
        }
        if (pArea->IsValid()) {
            pArea->RemoveInvalidConnections();
        } else {
            vecInvalidAreas.AddToTail(pArea);
        }
    }

    if (INavMeshListener* pListener = GetMeshListener()) {
        pListener->OnAreasRemoved(vecInvalidAreas.Count(), vecInvalidAreas.Base());
    }
}
