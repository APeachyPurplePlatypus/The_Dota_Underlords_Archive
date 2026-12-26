// src: RTTI (.?AVCParticleMgr@@, .?AVIParticlesLibHost@@ in client.dll)
// Reconstructed Source 2 client particleslib initialization TU:
//   - CParticleMgr::Init (client.dll:0xbc8ba0, 195 B, exact-refs)
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib.h"

bool CParticleMgr::Init(IParticlesLibHost* pHost) {
    ReleaseResources();
    m_pHost = pHost;
    m_bInitialized = true;
    return true;
}
