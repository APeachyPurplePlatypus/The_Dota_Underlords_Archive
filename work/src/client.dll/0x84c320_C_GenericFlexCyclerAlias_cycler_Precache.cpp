// src: RTTI (.?AVC_GenericFlexCyclerAlias_cycler@@ in client.dll:0x84c320, slot 5, 332 B, 5 chained chunks);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      twin of server.dll:0x83d200 (CGenericFlexCycler::Precache).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_generic_flex_cycler.h"
#include "source2/client_info_visibility_box.h"
#include "source2/fieldtype.h"
#include "../server.dll/include/EntityPrecacheContext.h"

// client.dll:0x84c320 (332 B)
void C_GenericFlexCyclerAlias_cycler::Precache(CEntityPrecacheContext* pContext) {
    Client_EntityInstanceBasePrecache(this, pContext);
    const char* pszEffect = GetParticleEffectName();
    if (pszEffect && pszEffect[0] != '\0') {
        IEntityResourceManifest* pManifest = pContext->m_pManifest;
        if (!pManifest) {
            pManifest = g_pEntitySystemManifest->m_pDefaultManifest;
        }
        if (!pManifest->IsSkippingPrecache()) {
            if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
                pManifest->AddParticleSystem(pszEffect);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
            }
        }
    }
    v216();

    constexpr uint32_t kModelKey = 0xc8bfbc06u;
    const CEntityKeyValues::KeyValueInfo_t& kv =
        GetEntityKeyValue(static_cast<CEntityKeyValues*>(pContext->m_pUnk00), kModelKey);
    if (kv.m_nType == FIELD_CSTRING) {
        const char* pszModel = static_cast<const char*>(kv.m_pValue);
        if (pszModel && pszModel[0] != '\0') {
            PrecacheModelResource(pszModel, pContext->m_pManifest);
        }
    }
}
