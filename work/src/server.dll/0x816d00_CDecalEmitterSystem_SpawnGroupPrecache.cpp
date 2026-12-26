// src: RTTI .?AVCDecalEmitterSystem@@ (vtable server.dll:0xf16388 of CAutoGameSystem, slot 12); str "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//      "vmat"; public Source SDK game/shared/decals.cpp (the member names).
// Adds the decal materials to the resources of a spawn group that is loaded by its name alone, without a certain entity lump.
#include "source2/decal_emitter_system.h"
#include "source2/server_entities.h"
#include "include/EntityPrecacheContext.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtensionSafe(const char* pszPath);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszLeft, const char* pszRight);

// guess: member names. m_hSpawnGroup: server.dll:0x3d45a4 looks it up in the spawn group callbacks
struct EventSpawnGroupPrecache_t {
    const char* m_pszSpawnGroupName;            // +0x00
    const char* m_pszEntityLumpName;            // +0x08
    uint32_t m_hSpawnGroup;                     // +0x10
    uint8_t m_Opaque14[0x30 - 0x14];
    IEntityResourceManifest* m_pManifest;       // +0x30
};

// src: the name in the warning
static inline void PrecacheMaterial(const char* pszPath, IEntityResourceManifest* pManifest) {
    if (!pManifest) {
        pManifest = g_pGameEntitySystem->m_pCurrentManifest;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pManifest->AddParticleSystem(pszPath);
}

static inline bool IsEmptyName(const char* pszName) {
    return !pszName || !pszName[0];
}

void CDecalEmitterSystem::SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg)
{
    if (IsEmptyName(msg.m_pszSpawnGroupName) || !IsEmptyName(msg.m_pszEntityLumpName)) {
        return;
    }
    int nDecals = m_AllDecals.Count();
    for (int i = 0; i < nDecals; i++) {
        const char* pszFileName = m_DecalFileNames.String(m_AllDecals[i].name);
        if (V_stricmp_fast(V_GetFileExtensionSafe(pszFileName), "vmat") == 0) {
            PrecacheMaterial(pszFileName, msg.m_pManifest);
        }
    }
}
