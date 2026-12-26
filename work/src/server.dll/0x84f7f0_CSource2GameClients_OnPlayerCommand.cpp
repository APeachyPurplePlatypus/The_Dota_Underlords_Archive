// src: RTTI (CSource2GameClients), schema (CBasePlayer), server.dll:0x84f7f0 (129 B)
#include "source2/server_entity_index_lookup.h"

void PlayerClientCommand_84f7f0(CBasePlayer* pPlayer, void* pArg); // server.dll:0x802140

class CSource2GameClients_84f7f0 {
public:
    void OnPlayerCommand(CEntityIndex nIndex, void* pArg);
};

void CSource2GameClients_84f7f0::OnPlayerCommand(CEntityIndex nIndex, void* pArg) {
    CBaseEntity* pEnt = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    if (pEnt && pEnt->IsPlayer()) {
        PlayerClientCommand_84f7f0(static_cast<CBasePlayer*>(pEnt), pArg);
    }
}
