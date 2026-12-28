// src: public Source SDK game/server/env_entity_maker.cpp CEnvEntityMaker::CheckSpawnThink, InputForceSpawn, InputForceSpawnAtEntityOrigin.
#include "source2/server_env_entity_maker.h"
#include "source2/entity_io.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_think.h"

const float ENTMAKER_THINK_INTERVAL = 0.5f; // public Source SDK env_entity_maker.cpp CheckSpawnThink (a literal there); guess: name

// server.dll:0x81f330 (272 B)
void CEnvEntityMaker::CheckSpawnThink() {
    Entity_SetNextThink(this, CurTime() + ENTMAKER_THINK_INTERVAL, ThinkContextToken());

    // Do we still have an instance to wait for?
    if (HandleIdentity(g_pEntityList, m_hCurrentInstance)) {
        if (m_spawnflags & SF_ENTMAKER_WAITFORDESTRUCTION)
            return;
    }

    if (!HasRoomToSpawn())
        return;
    if (!HasSpawnFlags(SF_ENTMAKER_IGNOREFACING) && IsPlayerLooking())
        return;

    SpawnEntity();
}

// server.dll:0x81f440 (222 B)
void CEnvEntityMaker::InputForceSpawn(inputdata_t& inputdata) {
    CPointTemplate* pTemplate = FindTemplate();
    if (!pTemplate)
        return;

    if (HasSpawnFlags(SF_ENTMAKER_CHECK_FOR_SPACE) && !HasRoomToSpawn()) {
        m_pOutputOnFailedSpawn.FireOutput(this, this);
        return;
    }
    if (HasSpawnFlags(SF_ENTMAKER_CHECK_PLAYER_LOOKING) && IsPlayerLooking()) {
        m_pOutputOnFailedSpawn.FireOutput(this, this);
        return;
    }

    SpawnEntity();
}

// server.dll:0x81f520 (279 B)
void CEnvEntityMaker::InputForceSpawnAtEntityOrigin(inputdata_t& inputdata) {
    CBaseEntity* pTargetEntity = FindEntityByName(nullptr, InputValueString(inputdata.value), this,
                                                  static_cast<CBaseEntity*>(inputdata.pActivator), static_cast<CBaseEntity*>(inputdata.pCaller));
    if (pTargetEntity)
        SpawnEntity(pTargetEntity->m_pGameSceneNode->GetAbsOrigin(), pTargetEntity->m_pGameSceneNode->GetAbsAngles());
}
