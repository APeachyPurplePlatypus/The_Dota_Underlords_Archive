#pragma once
// src: str "Attempted to find unknown particle system \"%s\"\n", "%s (%s) has no particle system name specified!\n"; expanded in
//      server.dll:0x762f60 / 0x7652b0 and client.dll:0x73e2f0 / 0x741370 (Precache of the particle entities). The first part is
//      also in server.dll:0xa71490 (0xa71490_CDevtestHierarchy2_Precache.cpp).
// Include the module's base entity header first (server_entities.h or client_entities.h).
#include "EntityPrecacheContext.h"

// src: server.dll:0xb19690, client.dll:0xa68790 (CEntityInstance::Precache)
void EntityInstance_Precache(CEntityInstance* pEntity, CEntityPrecacheContext* pContext);

// guess: name (public Source SDK PrecacheParticleSystem)
inline void PrecacheParticleSystemResource(const char* pszName, IEntityResourceManifest* pManifest) {
    if (!pManifest)
        pManifest = g_pEntitySystemManifest->m_pDefaultManifest;
    if (!pManifest->IsSkippingPrecache()) {
        if (V_GetFileExtension(pszName) || V_GetFileExtension(pszName))
            pManifest->AddParticleSystem(pszName);
        else
            Warning("Attempted to find unknown particle system \"%s\"\n", pszName);
    }
}

// guess: name. The empty string for a missing name, as in entity2_stack_annotation.h
inline const char* TextOrEmpty(const char* const& pszText) {
    return pszText ? pszText : "";
}

// guess: name. Precaches the effect of a particle entity, or tells the mapper that it has none.
inline void PrecacheEntityEffect(const CEntityInstance* pEntity, const char* pszEffect, CEntityPrecacheContext* pContext) {
    if (pszEffect && pszEffect[0] != '\0')
        PrecacheParticleSystemResource(pszEffect, pContext->m_pManifest);
    else
        Warning("%s (%s) has no particle system name specified!\n", pEntity->m_pEntity->m_designerName ? pEntity->m_pEntity->m_designerName : "", pEntity->m_pEntity->m_name ? pEntity->m_pEntity->m_name : "");
}
