// src: RTTI (.?AVCTriggerLerpObject@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_lerp_object.h);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_trigger.h & server_entities.h read-only.
// Reconstructed Source 2 server CTriggerLerpObject precache method (1 RVA / 176 B):
//   Precache (0x9852e0, 176 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_lerp_object.h"

// server.dll:0x9852e0 (176 B)
void CTriggerLerpObject::Precache(CLerpPrecacheContext* pCtx) {
    Server_LerpEntityInstancePrecache(this, pCtx);
    Server_LerpBaseModelPrecache(this, pCtx, 0, 0);
    const char* pszEffect = m_iszLerpEffect;
    if (pszEffect) {
        ILerpPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pLerpEntitySystem->m_pPrecacher;
        }
        if (!pPrecacher->IsComplete()) {
            if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
                pPrecacher->AddParticleSystem(pszEffect);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
            }
        }
    }
}
