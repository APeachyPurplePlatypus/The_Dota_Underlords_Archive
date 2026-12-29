// src: RTTI (.?AVCNavGameSystem@@ in server.dll, COL off=0x0);
//      str ("CNavGameSystem::PostSpawnGroupLoad (%s)\n",
//           "Navigation mesh was generated with non-default agent settings.  Please re-build map.\n",
//           "Navigation mesh was generated with non-default agent settings.",
//           "-- Please re-build map --");
//      server.dll:0xa03e30 (570 B, 7 chunks).
// Canonical recipe: engine (`14.29.30148 --profile valve /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/navlib_ext.h"
#include "source2/server_nav_gamesystem.h"
#include "source2/spawngroup_callback_g11.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

static inline int FindNavSpawnGroupIndex(
    const CUtlMap<uint32_t, NavMeshSpawnGroupEntry_t*, uint16_t>& mapSpawnGroupNavMeshes,
    SpawnGroupHandle_t hSpawnGroup) {
    return mapSpawnGroupNavMeshes.FindKey(hSpawnGroup);
}

// server.dll:0xa03e30 (570 B, 7 chunks)
void CNavGameSystem::PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) {
    if (LoggingSystem_IsChannelEnabled(g_LogChannelNav, LS_MESSAGE)) {
        LoggingSystem_Log(
            g_LogChannelNav,
            LS_MESSAGE,
            "CNavGameSystem::PostSpawnGroupLoad (%s)\n",
            msg.m_sSpawnGroupName.Get());
    }

    if (msg.m_sSpawnGroupName.IsEmpty() || !msg.m_sLandmarkName.IsEmpty()) {
        return;
    }

    int idx = FindNavSpawnGroupIndex(m_mapSpawnGroupNavMeshes, msg.m_hSpawnGroup);
    if (idx == m_mapSpawnGroupNavMeshes.InvalidIndex()) {
        return;
    }

    CNavMesh* pNavMesh = m_mapSpawnGroupNavMeshes[idx]->m_pNavMesh;
    if (!pNavMesh) {
        return;
    }

    CNavMesh* pPrevNavMesh = g_pTheNavMesh;
    SetCurrentNavMesh(pNavMesh);
    pNavMesh->OnPostSpawnGroupLoad();
    SetCurrentNavMesh(pPrevNavMesh);

    if (pNavMesh->m_areas.Count() != 0 &&
        pNavMesh->m_generationParams.m_nHullCount != g_DefaultNavGenParams.m_nHullCount) {
        Warning("Navigation mesh was generated with non-default agent settings.  Please re-build map.\n");
        g_pDebugOverlay->AddScreenTextOverlayAtLine(
            Vector2D(20.0f, 20.0f),
            0,
            "Navigation mesh was generated with non-default agent settings.",
            1.0f,
            ColorRGBA_t(255, 255, 100, 255),
            25.0);
        g_pDebugOverlay->AddScreenTextOverlayAtLine(
            Vector2D(20.0f, 20.0f),
            1,
            "-- Please re-build map --",
            1.0f,
            ColorRGBA_t(255, 255, 100, 255),
            25.0);
    }
}
