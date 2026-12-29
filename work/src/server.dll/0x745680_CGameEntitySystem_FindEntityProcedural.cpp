// src: RTTI .?AVCGameEntitySystem@@ (slot 12, server.dll:0x745680);
//      str "player", "pvsplayer", "picker", "SV", "%s:  Invalid entity search name %s\n";
//      public Source SDK game/shared/entitylist_base.cpp CGlobalEntityList::FindEntityProcedural
#include <string.h>
#include "source2/game_config_dac.h"
#include "source2/server_check_client.h"
#include "source2/server_entity_index_lookup.h"

extern CBaseConfiguration* g_pGameConfiguration; // src: server.dll:0x12a88d0
extern int32_t g_nServerEntityLogChannel;        // src: server.dll:0x127ebec

// src: public Source SDK game/server/util.cpp UTIL_FindClientInPVS (server.dll:0x98bab0)
CBaseEntity* UTIL_FindClientInPVS(CEntityInstance* pEntity, PVSInfo_t* pClientPVS);

// src: public Source 2 SDK tier1/strtools.h V_streq
static inline bool V_streq(const char* s1, const char* s2)
{
    return (s1 == s2) || (strcmp(s1, s2) == 0);
}

// src: public Source SDK game/server/util.cpp UTIL_PlayerByIndex
static inline CBasePlayer* GetServerPlayerByIndex(int nPlayer)
{
    if (nPlayer >= 1 && gpGlobals && nPlayer <= gpGlobals->m_nMaxClients) {
        if (CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, CEntityIndex(nPlayer))) {
            CBaseEntity* pEntity = pIdentity->m_pInstance;
            if (pEntity) {
                return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
            }
        }
    }
    return nullptr;
}

// server.dll:0x745680 (548 B, slot 12)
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

    if (!V_streq(pszCheck, "player")) {
        if (V_streq(pszCheck, "pvsplayer")) {
            if (pSearchingEntity) {
                return UTIL_FindClientInPVS(pSearchingEntity, &g_pCheckClient->m_ClientPVS);
            }
            if (pActivator) {
                return UTIL_FindClientInPVS(pActivator, &g_pCheckClient->m_ClientPVS);
            }
        } else if (V_streq(pszCheck, "picker")) {
            CBasePlayer* pPlayer = GetServerPlayerByIndex(1);
            return pPlayer->FindPickerEntity();
        } else {
            CEntityInstance* pEnt = g_pGameConfiguration->FindProceduralEntity(pszCheck);
            if (pEnt) {
                return pEnt;
            }

            pEnt = CEntitySystem::FindEntityProcedural(szName, pSearchingEntity, pActivator, pCaller);
            if (pEnt) {
                return pEnt;
            }

            if (LoggingSystem_IsChannelEnabled(g_nServerEntityLogChannel, LS_MESSAGE)) {
                LoggingSystem_Log(g_nServerEntityLogChannel, LS_MESSAGE, "%s:  Invalid entity search name %s\n", "SV", szName);
            }
            return nullptr;
        }
    }

    return GetServerPlayerByIndex(1);
}
