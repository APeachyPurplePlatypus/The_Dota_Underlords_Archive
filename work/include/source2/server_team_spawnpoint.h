#pragma once
// src: public Source SDK game/server/team_spawnpoint.h; layout by server.dll:0x96bcd0 (the output at +0x440, slot 210)
#include "source2/server_entities.h"

class CTeamSpawnPoint : public CPointEntity {
public:
    virtual bool IsValid(CBasePlayer* pPlayer); // slot 210 (+0x690)

    CEntityOutput m_OnPlayerSpawn; // +0x440
};
