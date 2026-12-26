// src: RTTI (.?AVCDecalGameSystemDebugVisualizer@@ in client.dll:0x843e50)
// Reconstructed CDecalGameSystemDebugVisualizer::~CDecalGameSystemDebugVisualizer.

#include "../../include/source2/client_decal_debug_visualizer.h"

CDecalGameSystemDebugVisualizer::~CDecalGameSystemDebugVisualizer() {
    g_pDecalDebugOverlaySystem->ReleaseDebugContext(m_pDebugContext);
}
