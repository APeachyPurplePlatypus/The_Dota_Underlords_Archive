// src: RTTI .?AVC_BaseAnimating@@ (vtable client.dll:0xe20598 slot 5), .?AVCBaseProp@@ (0xd8cf70 slot 5), .?AVC_CombatWeaponClone@@
//      (0xe71e90 slot 5), .?AVC_DevtestHierarchy2@@ (0xecc1f8 slot 5); str "Attempted to find unknown particle system \"%s\"\n",
//      "models/dev/error.vmdl"; twins of server.dll:0x6f2df0, 0x708a80, 0x870d30, 0xa71490.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_props.h"
#include "../../include/source2/client_devtest_hierarchy2.h"
#include "../server.dll/include/EntityPrecacheContext.h"

extern void Client_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: client.dll:0xa68790
extern void Client_BaseModelPrecache(C_BaseAnimating* pSelf, CEntityPrecacheContext* pContext, const char* pszDefaultModel, int nFlags); // src: client.dll:0x2609c0 guess: name

// client.dll:0x5e6200 (170 B)
void C_BaseAnimating::Precache(CEntityPrecacheContext* pContext) {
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
    v216(); // slot 216 (+0x6c0)
}

// client.dll:0x603390 (191 B)
void CBaseProp::Precache(CEntityPrecacheContext* pContext) {
    Client_BaseModelPrecache(this, pContext, "models/dev/error.vmdl", 0);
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
    v216(); // slot 216 (+0x6c0)
}

// client.dll:0x7efe60 (196 B)
void C_CombatWeaponClone::Precache(CEntityPrecacheContext* pContext) {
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
    v216(); // slot 216 (+0x6c0)
    Client_BaseModelPrecache(this, pContext, nullptr, 0);
}

// client.dll:0x9818c0 (213 B)
void C_DevtestHierarchy2::Precache(CEntityPrecacheContext* pContext) {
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
    v216(); // slot 216 (+0x6c0)
    PrecacheModelResource("models/survivors/survivor_gambler.vmdl", pContext->m_pManifest);
    PrecacheModelResource("models/w_models/weapons/w_desert_rifle.vmdl", pContext->m_pManifest);
}
