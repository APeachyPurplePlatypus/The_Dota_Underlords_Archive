// src: RTTI (.?AVCEnvExplosion@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_explosion.h);
//      str ("    magnitude: %i");
//      imp (tier0.dll!V_snprintf);
//      reads server_model_point_entity.h read-only.
// Reconstructed Source 2 server CEnvExplosion methods (1 RVA / 172 B):
//   DrawDebugTextOverlays (0x837710, 172 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_explosion.h"

// server.dll:0x837710 (172 B)
int32_t CEnvExplosion::DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags) {
    int32_t nOffset = Server_EnvExplosionBaseDrawDebugText(this, nDebugBits, nFlags);
    if ((nDebugBits & 1u) != 0 && (nFlags & 0x4000u) != 0) {
        char szMagnitudeText[512];
        V_snprintf(szMagnitudeText, sizeof(szMagnitudeText), "    magnitude: %i", m_iMagnitude);
        g_pEnvExplosionDebugOverlay->AddEntityText(this, nOffset, szMagnitudeText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
