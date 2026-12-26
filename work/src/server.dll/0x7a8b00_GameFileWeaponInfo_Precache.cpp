// src: RTTI GameFileWeaponInfo_t slot 0; str "Attempted to find unknown particle system \"%s\"\n"
#include <string.h>
#include "include/EntityPrecacheContext.h"

// The view of the weapon data that Precache needs. guess: names (from their use as models and particle systems)
struct GameFileWeaponInfo_t {
    virtual void Precache(CEntityPrecacheContext* pContext);

    const char* m_pszUnreferenced08;
    const char* m_pszUnreferenced10;
    const char* m_pszViewModel;           // +0x18
    const char* m_pszWorldModel;          // +0x20
    const char* m_pszUnreferenced28;
    const char* m_pszMuzzleFlashParticle; // +0x30
    const char* m_pszTracerParticle;      // +0x38
};

inline bool HasText(const char* psz) { return psz && static_cast<int>(strlen(psz)) > 0; }

// guess: name; expanded twice here and in CDevtestHierarchy2::Precache (0xa71490)
inline void PrecacheParticleSystem(const char* pszParticleSystem, IEntityResourceManifest* pManifest) {
    if (!pManifest)
        pManifest = g_pEntitySystemManifest->m_pDefaultManifest;
    if (!pManifest->IsSkippingPrecache()) {
        if (V_GetFileExtension(pszParticleSystem) || V_GetFileExtension(pszParticleSystem))
            pManifest->AddParticleSystem(pszParticleSystem);
        else
            Warning("Attempted to find unknown particle system \"%s\"\n", pszParticleSystem);
    }
}

// server.dll:0x7a8b00
void GameFileWeaponInfo_t::Precache(CEntityPrecacheContext* pContext) {
    if (HasText(m_pszViewModel))
        PrecacheModelResource(m_pszViewModel, pContext->m_pManifest);
    if (HasText(m_pszWorldModel))
        PrecacheModelResource(m_pszWorldModel, pContext->m_pManifest);
    if (HasText(m_pszMuzzleFlashParticle))
        PrecacheParticleSystem(m_pszMuzzleFlashParticle, pContext->m_pManifest);
    if (HasText(m_pszTracerParticle))
        PrecacheParticleSystem(m_pszTracerParticle, pContext->m_pManifest);
}
