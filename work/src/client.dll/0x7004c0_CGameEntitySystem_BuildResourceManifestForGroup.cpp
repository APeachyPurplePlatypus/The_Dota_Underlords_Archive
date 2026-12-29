// src: RTTI (??_7CGameEntitySystem@@6B@), str "GameSessionManifest.vrgrp",
//      public Source 2 SDK igamesystem.h (IGameSystem::BuildGameSessionManifest).
// Reconstructed Source 2 Translation Unit: CGameEntitySystem::BuildResourceManifestForGroup (slot 1)
// client.dll:0x7004c0, server.dll:0x7412f0 (333 B, 5 chained .pdata chunks)

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gameentitysystem.h"
#include "source2/gamesystem_events.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

struct EventBuildGameSessionManifest_t {
    IEntityResourceManifest* m_pResourceManifest; // +0x00 public Source 2 SDK
};

// src: guess - IEntityResourceManifestBuilder slot 1 override on CGameEntitySystem
// client.dll:0x7004c0, server.dll:0x7412f0 (333 B)
void CGameEntitySystem::BuildResourceManifestForGroup(const char* pszManifestName, const void* pContext,
                                                      IEntityResourceManifest* pResourceManifest) {
    bool bOldAllowPrecache = m_bAllowPrecache;
    m_bAllowPrecache = true;
    CEntitySystem::BuildResourceManifestForGroup(pszManifestName, pContext, pResourceManifest);
    if (V_stricmp_fast(pszManifestName, "GameSessionManifest.vrgrp") == 0) {
        IEntityResourceManifest* pPrevManifest = m_pCurrentManifest;
        m_pCurrentManifest = pResourceManifest;
        EventBuildGameSessionManifest_t msg = { pResourceManifest };
        DispatchGameSystemEvent<EventBuildGameSessionManifest_t, &IGameSystem::BuildGameSessionManifest>(msg);
        m_pCurrentManifest = pPrevManifest;
    }
    m_bAllowPrecache = bOldAllowPrecache;
}
