// src: public Source SDK 2013 game/server/nav_generate.cpp CNavMesh::RemoveJumpAreas; here a method of CNavGenerator.
#define GAME_DLL
#include "source2/server_navgen.h"
#include "source2/navlib_volumes.h"

extern ConVar nav_generate_fixup_jump_areas; // src: server.dll:0x1293e00, "Convert obsolete jump areas into 2-way connections"

enum { NAV_MESH_JUMP = 0x00000002 }; // public Source SDK nav.h

// server.dll:0xa0b0a0 (499 B)
void CNavGenerator::RemoveJumpAreas() {
    if (!nav_generate_fixup_jump_areas.GetBool())
        return;

    CUtlVector<CNavArea*> unusedAreas;
    for (int i = 0; i < m_pNavAreas->Count(); ++i) {
        CNavArea* testArea = (*m_pNavAreas)[i];
        if (!(testArea->m_nAttributeFlags & NAV_MESH_JUMP))
            continue;
        unusedAreas.AddToTail(testArea);
    }

    for (int i = 0; i < unusedAreas.Count(); ++i)
        g_pTheNavMesh->DestroyArea(unusedAreas[i]);

    m_pNavMesh->ClearAnalyzed();
    if (m_pNavMesh->m_pNavEditor)
        m_pNavMesh->m_pNavEditor->ClearEditState();
}
