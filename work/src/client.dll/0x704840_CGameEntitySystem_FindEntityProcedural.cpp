// src: RTTI .?AVCGameEntitySystem@@ (slot 12, client.dll:0x704840);
//      str "player", "pvsplayer", "picker", "CL", "%s:  Invalid entity search name %s\n";
//      public Source SDK game/shared/entitylist_base.cpp CGlobalEntityList::FindEntityProcedural
#define CLIENT_DLL
#include "source2/client_entity_index_lookup.h"
#include "source2/interfaces/iapp_system.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

// src: public Source 2 SDK tier1/strtools.h V_stricmp
static inline int V_stricmp(const char* s1, const char* s2)
{
    return (s1 == s2) ? 0 : V_stricmp_fast(s1, s2);
}

// src: guess - game-config / entity host interface (client.dll:0x1183018, server.dll:0x12a88d0), slot 19 (+0x98)
class IGameConfigEntityHost : public IAppSystem {
public:
    virtual void OnGameConfigInit() = 0;            // slot 11 (+0x58)
    virtual void OnGameConfigShutdown() = 0;        // slot 12 (+0x60)
    virtual void OnGameConfigActivate() = 0;        // slot 13 (+0x68)
    virtual void OnGameConfigDeactivate() = 0;      // slot 14 (+0x70)
    virtual void OnGameConfigLevelInit() = 0;       // slot 15 (+0x78)
    virtual void OnGameConfigLevelShutdown() = 0;   // slot 16 (+0x80)
    virtual void OnGameConfigPreUpdate() = 0;       // slot 17 (+0x88)
    virtual void OnGameConfigPostUpdate() = 0;      // slot 18 (+0x90)
    virtual CEntityInstance* FindProceduralEntity(const char* pszName) = 0; // slot 19 (+0x98)
};

extern IGameConfigEntityHost* g_pGameConfigEntityHost; // src: client.dll:0x1183018
extern int32_t g_nClientEntityLogChannel;              // src: client.dll:0x115ac8c

// src: public Source 2 SDK entity2/entitysystem.h CEntitySystem::GetEntityIdentity (CEntityIndex)
static inline CEntityIdentity* GetEntityIdentityByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex)
{
    if (static_cast<uint32_t>(nIndex.Get()) > 0x7FFEu)
        return nullptr;
    int nChunk = nIndex.Get() >> 9;
    if (static_cast<uint32_t>(nChunk) > 0x3Fu)
        return nullptr;
    CEntityIdentity* pChunk = pList->m_pIdentityChunks[nChunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nIndex.Get() & 0x1FFu];
    if (!pIdentity)
        return nullptr;
    if ((pIdentity->m_EHandle & 0x7FFFu) != static_cast<uint32_t>(nIndex.Get()))
        return nullptr;
    return pIdentity;
}

static inline C_BasePlayer* GetLocalPlayerByIndex(int nPlayer)
{
    if (nPlayer < 1 || nPlayer > g_pClientGlobalVars->m_nMaxClients)
        return nullptr;
    CEntityIdentity* pIdentity = GetEntityIdentityByIndex(&g_pClientEntitySystem->m_EntityList, CEntityIndex(nPlayer));
    C_BaseEntity* pEntity = pIdentity ? reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance) : nullptr;
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<C_BasePlayer*>(pEntity);
}

// src: public Source SDK game/shared/entitylist_base.cpp; client picker resolution is a no-op returning null
static inline CEntityInstance* FindClientPickerEntity()
{
    return nullptr;
}

// client.dll:0x704840 (362 B, slot 12)
CEntityInstance* CGameEntitySystem::FindEntityProcedural(
    const char* szName,
    CEntityInstance* pSearchingEntity,
    CEntityInstance* pActivator,
    CEntityInstance* pCaller)
{
    if (!szName || szName[0] != '!') {
        return nullptr;
    }

    const char* pszCheck = szName + 1;

    if (!V_stricmp(pszCheck, "player") || !V_stricmp(pszCheck, "pvsplayer")) {
        return reinterpret_cast<CEntityInstance*>(GetLocalPlayerByIndex(1));
    }

    if (!V_stricmp(pszCheck, "picker")) {
        CEntityInstance* pPicked = FindClientPickerEntity();
        if (pPicked) {
            return pPicked;
        }
    }

    CEntityInstance* pEnt = g_pGameConfigEntityHost->FindProceduralEntity(pszCheck);
    if (pEnt) {
        return pEnt;
    }

    pEnt = CEntitySystem::FindEntityProcedural(szName, pSearchingEntity, pActivator, pCaller);
    if (pEnt) {
        return pEnt;
    }

    if (LoggingSystem_IsChannelEnabled(g_nClientEntityLogChannel, LS_MESSAGE)) {
        LoggingSystem_Log(g_nClientEntityLogChannel, LS_MESSAGE, "%s:  Invalid entity search name %s\n", "CL", szName);
    }
    return nullptr;
}
