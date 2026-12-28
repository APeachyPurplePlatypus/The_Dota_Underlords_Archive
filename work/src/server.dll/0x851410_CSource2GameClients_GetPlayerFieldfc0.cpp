// src: RTTI (CSource2GameClients), schema (CBasePlayer::m_LastCmd +0xfb8, CUserCmd::command_number +0x8), server.dll:0x851410 (120 B)
#include "source2/server_entity_index_lookup.h"

class CSource2GameClients_851410 {
public:
    int32_t GetPlayerLastCommandNumber(CEntityIndex nIndex);
};

int32_t CSource2GameClients_851410::GetPlayerLastCommandNumber(CEntityIndex nIndex) {
    CBaseEntity* pEnt = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    if (pEnt && pEnt->IsPlayer()) {
        const CBasePlayer* pPlayer = static_cast<const CBasePlayer*>(pEnt);
        return pPlayer->m_LastCmd.command_number;
    }
    return 0;
}
