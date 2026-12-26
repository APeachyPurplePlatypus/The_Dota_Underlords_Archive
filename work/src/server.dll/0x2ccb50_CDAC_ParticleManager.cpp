// src: RTTI (.?AVCDAC_ParticleManager@@ in server.dll, COL off=0x0);
//      reads work/include/source2/server_dac_particlemgr.h.
// Reconstructed Source 2 server CDAC_ParticleManager methods (1 RVA / 70 B):
//   CreateParticleWithHandle (0x2cccd0, 70 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_particlemgr.h"

// server.dll:0x2cccd0 (70 B, slot 6)
void CDAC_ParticleManager::CreateParticleWithHandle(
    int32_t nIndex,
    const CDACParticleHandle& hHandle,
    const CDACParticleCreateInfo& info) {
    CDACParticleHandle localHandle = hHandle;
    CDACParticleCreateInfo localInfo = info;
    localInfo.m_pEntityForModifiers = nullptr;
    Server_BaseParticleCreateWithHandle(this, nIndex, localHandle, localInfo);
}
