// src: RTTI (.?AVCLightGlow@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_light_glow.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLightGlow method (1 RVA / 70 B):
//   Spawn (0x874fc0, 70 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_light_glow.h"

static int32_t s_nLightGlowUpdateTransmitDepth; // src: server.dll:0x1298bdc

// server.dll:0x874fc0 (70 B)
void CLightGlow::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_iEFlags |= 0x80;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nLightGlowUpdateTransmitDepth;
        UpdateTransmitState();
        --s_nLightGlowUpdateTransmitDepth;
    }
}
