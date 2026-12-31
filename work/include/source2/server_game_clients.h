#pragma once

#include "playerslot.h"
#include "server_entities.h"
#include "server_world_gamesystem.h"

// src: RTTI CSource2GameClients (vtable server.dll:0xf2b998, 39 slots; 0 to 10 are the IAppSystem methods). Slots 11 to 15 follow the
//      order of ISource2GameClients in the public Source 2 SDK (eiface.h).
class CSource2GameClients {
public:
    virtual void AppSystemSlot0(); virtual void AppSystemSlot1(); virtual void AppSystemSlot2(); virtual void AppSystemSlot3();
    virtual void AppSystemSlot4(); virtual void AppSystemSlot5(); virtual void AppSystemSlot6(); virtual void AppSystemSlot7();
    virtual void AppSystemSlot8(); virtual void AppSystemSlot9(); virtual void AppSystemSlot10();
    virtual bool ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, void* pArg5, int nArg6); // slot 11: server.dll:0x84eb30
    virtual void FirePlayerConnectEvent(CEntityIndex nSlot, int nUserID, const char* pszName, uint64_t xuid,
                                        const char* pszNetworkID, const char* pszAddress, bool bBot); // slot 12, src: guess - server.dll:0x84f880
    virtual void ClientsSlot13(); virtual void ClientsSlot14();
    virtual void ClientFullyConnect(CEntityIndex nIndex, CPlayerSlot nSlot); // slot 15 (+0x78): server.dll:0x84f590
    virtual void ClientsSlot16();
    virtual bool SetCommandClient(CPlayerSlot nSlot); // slot 17, src: guess - server.dll:0x8506f0
    virtual void ClientsSlot18(); virtual void ClientsSlot19();
    virtual void ClientsSlot20(); virtual void ClientsSlot21(); virtual void ClientsSlot22(); virtual void ClientsSlot23();
    virtual void ClientsSlot24(); virtual void ClientsSlot25(); virtual void ClientsSlot26();
    virtual void GetBugReportInfo(char* buf, int buflen); // slot 27 (+0xd8): server.dll:0x850990, public Source SDK eiface.h
    virtual void ClientsSlot28(); virtual void ClientsSlot29(); virtual void ClientsSlot30(); virtual void ClientsSlot31();
    virtual void ClientsSlot32(); virtual void ClientsSlot33(); virtual void ClientsSlot34(); virtual void ClientsSlot35();
    virtual void ClientsSlot36();
    virtual int GetPlayerTickBase(int nEntityIndex);    // slot 37, src: guess - server.dll:0x851390
    virtual int GetLastCommandNumber(int nEntityIndex); // slot 38, src: guess - server.dll:0x851410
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

// src: public Source SDK game/server/sceneentity.h (server.dll:0x9473f0 fills 5 entries of 0x284 B)
struct RecentNPCSpeech_t {
    float time;          // +0x000
    char name[512];      // +0x004
    char sceneName[128]; // +0x204
};
static_assert(sizeof(RecentNPCSpeech_t) == 0x284, "RecentNPCSpeech_t size");

int GetRecentNPCSpeech(RecentNPCSpeech_t speech[5]); // src: server.dll:0x9473f0
