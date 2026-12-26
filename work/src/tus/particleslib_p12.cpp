// src: client.dll:0xbc5f90 (CParticleCallbackList::FlushCallbacks, 139 B)
//      client.dll:0xbc6900 (CParticleColorSet::ApplyColor, 48 B, exact-refs)
//      client.dll:0xbca630 (CParticleJobUpdater::~CParticleJobUpdater, 126 B)
// Reconstructed Source 2 client particleslib Phase 12 TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib_p12.h"

// src: client.dll:0xbc5f90 (139 B)
void CParticleCallbackList::FlushCallbacks() {
    for (int i = 0; i < m_Callbacks.m_Size; ++i) {
        m_Callbacks.Element(i)();
    }
    m_Callbacks.RemoveAll();
}

// src: client.dll:0xbc6900 (48 B, exact-refs)
void CParticleColorSet::ApplyColor() {
    m_pCollection->SetColor(m_r, m_g, m_b, m_a);
}

// src: client.dll:0xbca630 (126 B)
CParticleJobUpdater::~CParticleJobUpdater() {
    Shutdown();
}
