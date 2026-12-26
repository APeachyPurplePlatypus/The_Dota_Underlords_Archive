// src: RTTI (.?AVCEconEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_econ_entity.h);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEconEntity method (1 RVA / 170 B):
//   Precache (0x6f2df0, 170 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_econ_entity.h"

// server.dll:0x6f2df0 (170 B)
void CEconEntity::Precache(CEconEntityPrecacheCtx* pCtx) {
    Server_EconEntityBasePrecache(this, pCtx);
    const char* pszEffect = GetParticleEffectName();
    if (pszEffect && pszEffect[0] != '\0') {
        IEconEntityPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pEconEntitySystem->m_pPrecacher;
        }
        if (!pPrecacher->IsComplete()) {
            if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
                pPrecacher->AddParticleSystem(pszEffect);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
            }
        }
    }
    AnimSlot220();
}
