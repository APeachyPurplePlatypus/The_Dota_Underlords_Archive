// src: RTTI .?AVCDecalGameSystemDebugVisualizer@@ (the 0x18-byte object made here, vtable client.dll:0xe863f0); called with true,
//      false or a toggle from the command handler client.dll:0x842810 (`this` = CDecalGameSystem).
#include "source2/tier0_memalloc.h"
#include "source2/client_decal_game_system.h"
#include "source2/client_decal_debug_visualizer.h"
#include "source2/interfaces/iengineservicemgr.h"

// client.dll:0x842710 (248 B), written by opus56c; link-time group of one member. The object build makes the stores to the
// new object and to m_pDebugVisualizer before it loads the two interface pointers, the shipped code and the link load first.
void CDecalGameSystem::ShowDebugVisualizer(bool bShow)
{
    if (bShow == (m_pDebugVisualizer != nullptr))
        return;

    if (m_pDebugVisualizer) {
        IDebugVisualizer* pVisualizer = g_pEngineServiceMgr->GetDebugVisualizerMgr()->RemoveVisualizer(DECAL_DEBUG_VISUALIZER_ID);
        if (pVisualizer) {
            delete pVisualizer;
            m_pDebugVisualizer = nullptr;
        }
    } else {
        m_pDebugVisualizer = new CDecalGameSystemDebugVisualizer(this);
        g_pEngineServiceMgr->GetDebugVisualizerMgr()->AddVisualizer(DECAL_DEBUG_VISUALIZER_ID, m_pDebugVisualizer, 0);
    }
}
