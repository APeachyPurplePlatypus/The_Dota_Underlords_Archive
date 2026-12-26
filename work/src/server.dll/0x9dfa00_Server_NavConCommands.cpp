// src: str (18 server.dll nav_* ConCommands: 0x9dfa00..0xa18030, 18 rows / 1,813 B);
//      reads frozen client_command_args.h & server_entities.h read-only.
// Reconstructed Source 2 server navigation mesh console commands.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_nav_concommands.h"

using namespace ServerNavCmdDetail;

// server.dll:0x9dfa00 (72 B) - nav_delete
void CC_Nav_Delete(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || g_pNavEditConVar->m_nValue == 0) {
        return;
    }
    g_pNavMesh->m_pEditor->CommandDelete();
}

// server.dll:0x9dfa50 (72 B) - nav_delete_marked
void CC_Nav_DeleteMarked(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || g_pNavEditConVar->m_nValue == 0) {
        return;
    }
    g_pNavMesh->m_pEditor->CommandDeleteMarked();
}

// server.dll:0x9dfaa0 (123 B) - nav_delete_all_hull
void CC_Nav_DeleteAllHull(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (!IsCommandIssuedByServerAdmin() || g_pNavEditConVar->m_nValue == 0) {
        return;
    }
    if (args.ArgC() < 2) {
        Msg("Needs a hull\n");
        return;
    }
    int32_t nHull = V_atoi(args.m_ppArgv[1]);
    g_pNavMesh->m_pEditor->CommandDeleteAllHull(nHull);
}

// server.dll:0x9e0b90 (79 B) - nav_raise_drag_volume_max
void CC_Nav_RaiseDragVolumeMax(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    CNavEditorContext* pEditor = g_pNavMesh->m_pEditor;
    pEditor->m_nDragVolumeMaxZ += 32;
    g_NavDragVolumeMaxZ.SetValue(pEditor->m_nDragVolumeMaxZ);
}

// server.dll:0x9e0be0 (86 B) - nav_lower_drag_volume_max
void CC_Nav_LowerDragVolumeMax(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    CNavEditorContext* pEditor = g_pNavMesh->m_pEditor;
    int32_t nNewVal = pEditor->m_nDragVolumeMaxZ - 32;
    if (nNewVal < 0) {
        nNewVal = 0;
    }
    pEditor->m_nDragVolumeMaxZ = nNewVal;
    g_NavDragVolumeMaxZ.SetValue(nNewVal);
}

// server.dll:0x9e0c40 (86 B) - nav_raise_drag_volume_min
void CC_Nav_RaiseDragVolumeMin(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    CNavEditorContext* pEditor = g_pNavMesh->m_pEditor;
    int32_t nNewVal = pEditor->m_nDragVolumeMinZ - 32;
    if (nNewVal < 0) {
        nNewVal = 0;
    }
    pEditor->m_nDragVolumeMinZ = nNewVal;
    g_NavDragVolumeMinZ.SetValue(nNewVal);
}

// server.dll:0x9e0ca0 (79 B) - nav_lower_drag_volume_min
void CC_Nav_LowerDragVolumeMin(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    CNavEditorContext* pEditor = g_pNavMesh->m_pEditor;
    pEditor->m_nDragVolumeMinZ += 32;
    g_NavDragVolumeMinZ.SetValue(pEditor->m_nDragVolumeMinZ);
}

// server.dll:0x9e1080 (72 B) - nav_select_blocked_areas
void CC_Nav_SelectBlockedAreas(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || g_pNavEditConVar->m_nValue == 0) {
        return;
    }
    g_pNavMesh->m_pEditor->CommandSelectBlockedAreas();
}

// server.dll:0x9e1650 (148 B) - nav_save
void CC_Nav_Save(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    if (g_pNavMesh->Save(g_pNavGlobals->m_pszMapName)) {
        Msg("Navigation map '%s' saved.\n", g_pNavMesh->GetFilename(g_pNavGlobals->m_pszMapName));
    } else {
        const char* pszFilename = g_pNavMesh->GetFilename(g_pNavGlobals->m_pszMapName);
        Msg("ERROR: Cannot save navigation map '%s'.\n", pszFilename ? pszFilename : "(null)");
    }
}

// server.dll:0x9e16f0 (90 B) - nav_load
void CC_Nav_Load(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    NavLoadFromDisk(g_pNavGlobals->m_pszMapName, &NavOnLoadComplete);
    if (!g_pNavMesh) {
        Msg("ERROR: Navigation Mesh load failed.\n");
    }
}

// server.dll:0x9e1920 (206 B) - nav_use_place
void CC_Nav_UsePlace(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    if (args.ArgC() == 1) {
        CNavMeshHost* pMesh = g_pNavMesh;
        pMesh->m_PlaceDir.PrintPlace(pMesh->m_pEditor->m_nCurrentPlace);
        return;
    }
    uint32_t nPlace = g_pNavMesh->m_PlaceDir.FindPlaceByName(args.Arg(1));
    if (nPlace == 0) {
        Msg("Ambiguous\n");
        return;
    }
    Msg("Current place set to '%s'\n", g_pNavMesh->m_PlaceDir.PlaceToName(nPlace));
    g_pNavMesh->m_pEditor->m_nCurrentPlace = nPlace;
}

// server.dll:0x9e1e00 (83 B) - nav_generate
void CC_Nav_Generate(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || !g_pNavGameRules) {
        return;
    }
    NavEnsureReadyForEdit();
    INavMeshGenerator* pGen = g_pNavMesh->m_pGen;
    if (pGen) {
        pGen->Generate(false);
    }
}

// server.dll:0x9e1e60 (83 B) - nav_generate_incremental
void CC_Nav_GenerateIncremental(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || !g_pNavGameRules) {
        return;
    }
    NavEnsureReadyForEdit();
    INavMeshGenerator* pGen = g_pNavMesh->m_pGen;
    if (pGen) {
        pGen->Generate(true);
    }
}

// server.dll:0x9e1ec0 (96 B) - nav_analyze
void CC_Nav_Analyze(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || g_pNavEditConVar->m_nValue == 0 || !g_pNavGameRules) {
        return;
    }
    NavEnsureReadyForEdit();
    INavMeshGenerator* pGen = g_pNavMesh->m_pGen;
    if (pGen) {
        pGen->Analyze(false);
    }
}

// server.dll:0x9e1f20 (197 B) - nav_analyze_scripted
void CC_Nav_AnalyzeScripted(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    bool bForce;
    if (args.ArgC() > 0) {
        const char* pszArg = (args.ArgC() <= 1) ? "" : args.m_ppArgv[1];
        bForce = (pszArg && V_stricmp_fast(pszArg, "force") == 0);
    } else {
        bForce = false;
    }
    CNavMeshHost* pMesh = g_pNavMesh;
    if (pMesh->m_bIsAnalyzed && !bForce) {
        g_pNavEngineServer->ServerCommand("quit\n");
        return;
    }
    if (g_pNavEditConVar->m_nValue != 0) {
        INavMeshGenerator* pGen = pMesh->m_pGen;
        if (pGen) {
            pGen->Analyze(true);
        }
    }
}

// server.dll:0x9e1ff0 (84 B) - nav_mark_walkable
void CC_Nav_MarkWalkable(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin() || !g_pNavGameRules || !g_pNavMesh) {
        return;
    }
    NavEnsureReadyForEdit();
    g_pNavMesh->m_pEditor->CommandMarkWalkable();
}

// server.dll:0x9e2050 (66 B) - nav_clear_walkable_marks
void CC_Nav_ClearWalkableMarks(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    INavMeshGenerator* pGen = g_pNavMesh->m_pGen;
    if (pGen) {
        pGen->ClearWalkableMarks();
    }
}

// server.dll:0xa18030 (200 B) - nav_subdivide
void CC_Nav_Subdivide(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (!IsCommandIssuedByServerAdmin()) {
        return;
    }
    CNavMeshHost* pMesh = g_pNavMesh;
    if (!pMesh) {
        return;
    }
    int32_t nDepth = 1;
    if (args.ArgC() == 2) {
        nDepth = atoi(args.m_ppArgv[1]);
        pMesh = g_pNavMesh;
    }
    CNavSubdivideContext subdiv;
    subdiv.m_pMesh = pMesh;
    subdiv.m_nDepth = nDepth;
    CNavEditorContext* pEditor = pMesh->m_pEditor;
    CNavMeshHost* pOwner = pEditor->m_pMesh;
    int32_t nCount = pOwner->m_nSelectedCount;
    if (nCount == 0) {
        if (pEditor->m_pMarkedArea) {
            subdiv.SubdivideArea(pEditor->m_pMarkedArea, true, true, subdiv.m_nDepth);
        }
        return;
    }
    CNavAreaRef** pCur = pOwner->m_ppSelectedAreas;
    CNavAreaRef** pEnd = pCur + nCount;
    for (; pCur != pEnd; ++pCur) {
        subdiv.SubdivideArea(*pCur, true, true, subdiv.m_nDepth);
    }
}
