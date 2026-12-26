// src: RTTI .?AVCDebugOverlayGameSystem@@ (vtable slot 38 client.dll:0xe531d0, visualizer slots 0xe531a8)
// CDebugOverlayGameSystem: destructor and the functions that visit the overlay pair of every spawn group (the table walks are
// the public SDK's CUtlHashtable::FirstHandle / NextHandle / RemoveAll).
// Recipe: game area, 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/debug_overlay_game_system.h"

void operator delete(void* pMem, size_t nSize); // src: client.dll:0xacbeb0

#define FOR_EACH_HASHTABLE(table, iter) \
    for (unsigned int iter = (table).FirstHandle(); iter != (table).InvalidHandle(); iter = (table).NextHandle(iter)) // public SDK utlhashtable.h

// client.dll:0x6d9350 (247 B) guess: name
void DebugOverlay_EndScope() {
    CDebugOverlayGameSystem* pSystem = g_pDebugOverlayGameSystem;
    g_pCurrentDebugOverlay->PopScope();
    FOR_EACH_HASHTABLE(pSystem->m_SpawnGroupOverlays, i) {
        SpawnGroupDebugOverlays_t& overlays = pSystem->m_SpawnGroupOverlays.Element(i);
        overlays.m_nScope = 0;
        IDebugOverlay* pOverlay = pSystem->GetActiveOverlay(overlays);
        if (pOverlay)
            pOverlay->PopScope();
    }
}

// client.dll:0x6d9f30 (302 B)
void CDebugOverlayGameSystem::SetTimeRange(float flStart, float flEnd) {
    m_pChannelA->SetTimeRange(flEnd, flStart);
    m_pChannelB->SetTimeRange(flEnd, flStart);
    FOR_EACH_HASHTABLE(m_SpawnGroupOverlays, i) {
        SpawnGroupDebugOverlays_t& overlays = m_SpawnGroupOverlays.Element(i);
        if (overlays.m_pOverlay)
            overlays.m_pOverlay->SetTimeRange(flEnd, flStart);
        if (overlays.m_pPausedOverlay)
            overlays.m_pPausedOverlay->SetTimeRange(flEnd, flStart);
    }
}

// The factory instance emits the class's scalar deleting destructor,
// client.dll:0x6d9450 (185 B). Its CreateGameSystem is client.dll:0x71d8f0.
template class CGameSystemReallocatingFactory<CDebugOverlayGameSystem, CDebugOverlayGameSystem>;
