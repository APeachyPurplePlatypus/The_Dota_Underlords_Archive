// src: RTTI (.?AVCDebugOverlayGameSystem@@, vtable client.dll:0xe531d0 slot 9 = GameDeactivate);
//      client.dll:0x6d9830 (473 B, 5 chained unwind chunks) — CDebugOverlayGameSystem::GameDeactivate.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
// Compiled with canonical /GL LTCG so MSVC schedules loading g_pEngineServiceMgr's vtable ahead of
// nulling g_pParticleDebugOverlay (client.dll:0x6d99b7..0x6d99ba), matching client_debug_overlay_onupdate.cpp.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_decal_debug_visualizer.h"
#include "source2/debug_overlay_game_system.h"
#include "source2/interfaces/iengineservicemgr.h"
#include "source2/vscript_concmd_g13.h"

extern IDebugOverlaySystem* g_pDebugOverlaySystem; // src: client.dll:0x111bd68

// String token hash for the debug overlay visualizer (paired with client.dll:0x6d9690 GameActivate).
static const uint32_t DEBUG_OVERLAY_VISUALIZER_ID = 0x5e13f7ec; // src: client.dll:0x6d99c7 guess: name

// client.dll:0x6d9830 (473 B, 5 chained chunks)
void CDebugOverlayGameSystem::GameDeactivate(const EventGameDeactivate_t& msg) {
    (void)msg;
    for (unsigned int i = m_SpawnGroupOverlays.FirstHandle();
         i != m_SpawnGroupOverlays.InvalidHandle();
         i = m_SpawnGroupOverlays.NextHandle(i)) {
        SpawnGroupDebugOverlays_t& overlays = m_SpawnGroupOverlays.Element(i);
        if (overlays.m_pOverlay != nullptr) {
            g_pDebugOverlaySystem->ReleaseDebugContext(overlays.m_pOverlay);
        }
        if (overlays.m_pPausedOverlay != nullptr) {
            g_pDebugOverlaySystem->ReleaseDebugContext(overlays.m_pPausedOverlay);
        }
    }
    m_SpawnGroupOverlays.Purge();

    if (g_pVScriptVM != nullptr && m_pFrameTimer != nullptr) {
        g_pVScriptVM->RemoveInstance(m_pFrameTimer);
        m_pFrameTimer = nullptr;
    }

    g_pCurrentDebugOverlay = nullptr;
    g_pDebugOverlay = nullptr;
    g_pPausedDebugOverlay = nullptr;
    g_pParticleDebugOverlay = nullptr;

    g_pEngineServiceMgr->GetDebugVisualizerMgr()->RemoveVisualizer(DEBUG_OVERLAY_VISUALIZER_ID);
    g_pDebugOverlaySystem->ReleaseDebugContext(m_pChannelA);
    g_pDebugOverlaySystem->ReleaseDebugContext(m_pChannelB);
}
