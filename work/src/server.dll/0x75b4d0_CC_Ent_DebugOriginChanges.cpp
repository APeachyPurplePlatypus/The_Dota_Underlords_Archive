// src: str "ent_debug_origin_changes", "turn on, off, or toggle origin changes on server for entity by index" (command registration
//      server.dll:0x6394d); schema CGameSceneNode::m_bDebugAbsOriginChanges
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/entity_index_in_use.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszText);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

extern int LOG_SERVER; // src: server.dll:0x127ebec guess: name

inline CBaseEntity* UTIL_EntityByIndex(CEntityIndex nIndex) {
    return EntityInUseByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
}

// server.dll:0x75b4d0
void CC_Ent_DebugOriginChanges(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_WARNING))
            LoggingSystem_Log(LOG_SERVER, LS_WARNING,
                "usage:  %s <entindex> [<on|off>] -- if on/off not specified then toggle\n", args[0]);
        return;
    }
    CBaseEntity* pEntity = UTIL_EntityByIndex(V_atoi(args[1]));
    if (!pEntity)
        return;
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    if (!pNode)
        return;
    bool bDebug = !pNode->m_bDebugAbsOriginChanges;
    if (args.ArgC() >= 3) {
        const char* pszState = args[2];
        if (V_stricmp_fast(pszState, "on") == 0)
            bDebug = true;
        else if (V_stricmp_fast(pszState, "off") == 0)
            bDebug = false;
    }
    if (bDebug != pNode->m_bDebugAbsOriginChanges) {
        if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_WARNING)) {
            CEntityIndex nOwnerIndex = static_cast<CBaseEntity*>(pNode->m_pOwner)->GetEntityIndex();
            LoggingSystem_Log(LOG_SERVER, LS_WARNING, "debug of origin changes for %d set to %s\n", nOwnerIndex.Get(),
                bDebug ? "on" : "off");
        }
        pNode->m_bDebugAbsOriginChanges = bDebug;
    }
}
