// src: RTTI .?AVCDebugOverlayGameSystem@@ (vtable slot 38 client.dll:0xe531d0, visualizer slots 0xe531a8)
// CDebugOverlayGameSystem::OnUpdate (client.dll:0x6d9da0, 297 B, chained: 0x6d9da0 + 0x6d9e33 + 0x6d9eb9).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the m_SpawnGroupOverlays count/base loads ahead of storing g_pCurrentDebugOverlay and
// g_pParticleDebugOverlay (client.dll:0x6d9de6..0x6d9df5).
#include "source2/debug_overlay_game_system.h"

#define FOR_EACH_HASHTABLE(table, iter) \
    for (unsigned int iter = (table).FirstHandle(); iter != (table).InvalidHandle(); iter = (table).NextHandle(iter)) // public SDK utlhashtable.h

// client.dll:0x6d9da0 (297 B, chained: 0x6d9da0 + 0x6d9e33 + 0x6d9eb9)
void CDebugOverlayGameSystem::OnUpdate(float flTime, bool bPaused) {
    m_pChannelA->Update(flTime);
    m_pChannelB->Update(flTime);
    IDebugOverlay* pOverlay = g_pDebugOverlay;
    m_bOverlayPaused = bPaused;
    if (bPaused)
        pOverlay = g_pPausedDebugOverlay;
    g_pCurrentDebugOverlay = pOverlay;
    g_pParticleDebugOverlay = pOverlay;
    FOR_EACH_HASHTABLE(m_SpawnGroupOverlays, i) {
        SpawnGroupDebugOverlays_t& overlays = m_SpawnGroupOverlays.Element(i);
        if (overlays.m_pOverlay)
            overlays.m_pOverlay->Update(flTime);
        if (overlays.m_pPausedOverlay)
            overlays.m_pPausedOverlay->Update(flTime);
    }
}
