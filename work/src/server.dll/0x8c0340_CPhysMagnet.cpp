// src: RTTI (.?AVCPhysMagnet@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_magnet.h);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysMagnet methods (2 RVAs / 244 B):
//   Precache (0x8c0340, 187 B), UpdateOnRemove (0x8d59d0, 57 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_magnet.h"

// server.dll:0x8c0340 (187 B)
void CPhysMagnet::Precache(CPhysMagnetPrecacheContext* pCtx) {
    Server_PhysMagnetPrecacheModel(this, pCtx, nullptr, 0u);
    Server_PhysMagnetBasePrecache(this, pCtx);
    const char* pszParticle = GetParticleEffectName();
    if (pszParticle && pszParticle[0] != '\0') {
        IPhysMagnetPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pPhysMagnetEntitySystem->m_pPrecacher;
        }
        if (!pPrecacher->IsComplete()) {
            if (V_GetFileExtension(pszParticle) || V_GetFileExtension(pszParticle)) {
                pPrecacher->AddParticleSystem(pszParticle);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszParticle);
            }
        }
    }
    AnimSlot220();
}

// server.dll:0x8d59d0 (57 B)
void CPhysMagnet::UpdateOnRemove() {
    Server_PhysMagnetDetachAll(this);
    if (m_bHasAnimGraphCache) {
        m_bHasAnimGraphCache = false;
    }
    Server_PhysMagnetGlowDestroy(m_Glow, false);
    Server_PhysMagnetBaseUpdateOnRemove(this);
}
