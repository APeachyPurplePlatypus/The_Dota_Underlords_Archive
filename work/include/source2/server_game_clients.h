#pragma once

#include "server_entities.h"
#include "server_world_gamesystem.h"

// src: RTTI CSource2GameClients
class CSource2GameClients {
public:
    bool ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, void* pArg5, int nArg6);
    void FirePlayerConnectEvent(CEntityIndex nSlot, int nUserID, const char* pszName, uint64_t xuid,
                                const char* pszNetworkID, const char* pszAddress, bool bBot); // src: guess - server.dll:0x84f880 (vtable slot 12)
    int GetLastCommandNumber(int nEntityIndex); // src: guess - server.dll:0x851410
    int GetPlayerTickBase(int nEntityIndex); // src: guess - server.dll:0x851390
};

// src: guess - server.dll:0x851396 resolves an entity index without a serial number.
inline CBaseEntity* FindWorldEntityByIndex(CGameEntitySystem* system, int index) {
    if (static_cast<unsigned>(index) > MAX_TOTAL_ENTITIES - 2)
        return nullptr;

    int chunkIndex = index >> 9;
    if (static_cast<unsigned>(chunkIndex) > MAX_ENTITY_LISTS - 1)
        return nullptr;

    CEntityIdentity* chunk = system->m_EntityList.m_pIdentityChunks[chunkIndex];
    if (!chunk)
        return nullptr;

    CEntityIdentity* identity = &chunk[index & (MAX_ENTITIES_IN_LIST - 1)];
    if (!identity || (identity->m_EHandle & (MAX_TOTAL_ENTITIES - 1)) != static_cast<unsigned>(index))
        return nullptr;

    return identity->m_pInstance;
}
