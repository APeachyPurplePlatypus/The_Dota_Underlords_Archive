// src: RTTI (.?AVCNavVolumeMarkupVolume@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_navvolume.h)
// Reconstructed Source 2 server CNavVolumeMarkupVolume method (1 RVA / 98 B):
//   Draw (0xa55db0, 98 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_navvolume.h"

// server.dll:0xa55db0 (98 B)
void CNavVolumeMarkupVolume::Draw(float flDuration) {
    if (m_pMarkupEntity) {
        CNavDebugColor color = { 200, 150, 150, 255 };
        g_pDebugOverlayNav->AddBoxOverlay(
            g_NavVec3Origin,
            m_vWorldMins,
            m_vWorldMaxs,
            g_NavQAngleZero,
            color,
            true,
            static_cast<double>(flDuration));
    }
}
