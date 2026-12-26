// src: RTTI (CSource2GameClients), schema (CBasePlayer::m_nTickBase +0x137c), server.dll:0x851390 (120 B)
#include "source2/server_entity_index_lookup.h"

class CSource2GameClients_851390 {
public:
    uint32_t GetPlayerTickBase(CEntityIndex nIndex);
};

uint32_t CSource2GameClients_851390::GetPlayerTickBase(CEntityIndex nIndex) {
    CBaseEntity* pEnt = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    if (pEnt && pEnt->IsPlayer()) {
        return static_cast<CBasePlayer*>(pEnt)->m_nTickBase;
    }
    return 0;
}
