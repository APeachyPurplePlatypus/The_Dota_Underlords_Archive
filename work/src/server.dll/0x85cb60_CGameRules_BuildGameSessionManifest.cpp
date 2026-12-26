// src: public Source 2 SDK igamesystem.h (BuildGameSessionManifest), entity2/entitysystem.h (BuildResourceManifest).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_spawner.h"
#include "source2/server_gameinterface.h"
#include "source2/server_entities.h"

struct EventBuildGameSessionManifest_t {
    IEntityResourceManifest* m_pResourceManifest; // +0x00 public SDK
};

// server.dll:0x85cb60 (443 B)
void CGameRules::BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) {
    g_pServerStringTableOps->RegisterTable(true, "ParticleEffect", -1, nullptr);
    g_pServerStringTableOps->RegisterTable(true, "ParticleEffectStop", -1, nullptr);

    IEntityResourceManifest* pResourceManifest = msg.m_pResourceManifest;
    CEntityKeyValues* pKeyValues = new CEntityKeyValues;
    pKeyValues->AddRef();
    {
        CEntityKeyValuesArenaScope arenaScope(pKeyValues);
        pKeyValues->SetString(0xc61b1c62u, "player"); // "classname"
        arenaScope.Clear();
        g_pGameEntitySystem->BuildResourceManifest(~0u, 1, &pKeyValues, nullptr,
                                                   pResourceManifest ? pResourceManifest : g_pGameEntitySystem->m_pCurrentManifest);
        pKeyValues->Release();
    }
}
