// src: data description server.dll:0xa6b110 (names the think function); str "SV:  CInfoSpawnGroupLoadUnload:  LOAD FINISH %s/%s]\n".
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_curtime.h"

extern int LOG_SPAWNGROUP; // src: server.dll:0x127ebec; name as in 0xa6c1d0

#define TICK_NEVER_THINK (-1) // public Source SDK

// server.dll:0xa6c070 (346 B)
void CInfoSpawnGroupLoadUnload::SpawnGroupLoadingThink() {
    SetNextThink(CurTime(), CUtlStringToken());

    bool bLoaded = engine->IsSpawnGroupLoaded(m_hSpawnGroup);
    engine->IsSpawnGroupLoading(m_hSpawnGroup);
    if (!bLoaded)
        return;

    if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_WARNING))
        LoggingSystem_Log(LOG_SPAWNGROUP, LS_WARNING, "SV:  CInfoSpawnGroupLoadUnload:  LOAD FINISH %s/%s]\n", m_iszSpawnGroupName.String(),
                          m_iszSpawnGroupFilterName.String());

    m_bStreamingStarted = false;
    SetNextThink(TICK_NEVER_THINK, CUtlStringToken());
    m_OnSpawnGroupLoadFinished.FireOutput(this, this);
}
