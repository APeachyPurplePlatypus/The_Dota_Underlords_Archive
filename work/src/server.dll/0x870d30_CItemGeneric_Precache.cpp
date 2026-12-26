// src: RTTI (.?AVCItemGeneric@@ in server.dll, COL off=0x0);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
// Reconstructed CItemGeneric::Precache (server.dll:0x870d30, chained, 196 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).
// Declaration lives in include/CItemGenericPrecache.h (partial class: only the slots this uses).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CItemGenericPrecache.h"

void CItemGeneric::Precache(CSimplePropPrecacheCtx* pCtx) {
    Server_SimplePropEntityPrecache(this, pCtx);
    const char* pszEffect = GetParticleEffectName();
    if (pszEffect && pszEffect[0] != '\0') {
        ISimplePropPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pSimplePropEntitySystem->m_pPrecacher;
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
    Server_SimplePropBaseModelPrecache(this, pCtx, nullptr, 0);
}
