// src: str "ent_script_dump" @ 0xe134e8, "Dumps the names and values of this entity's script scope to the console..." @ 0xe13440
//      (ConCommand registered at server.dll:0x051970); public Source SDK game/server/baseentity.cpp CON_COMMAND( ent_script_dump )
#include "source2/server_entity_index_lookup.h"
#include "source2/client_command_args.h"

extern CBaseEntity* GetNextCommandEntity(CBasePlayer* pPlayer, const char* pszName, CBaseEntity* pEnt); // src: server.dll:0x790ad0
extern void DumpEntityScriptScope(CBaseEntity* pEntity); // src: guess - server.dll:0xb18800 (dumps an entity's script scope to the console)

inline CBaseEntity* GetWorldEntityByIndex(CEntityIndex nIndex) {
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

inline CBasePlayer* UTIL_GetListenServerHost() {
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1)
        return nullptr;
    return ToBasePlayer(GetWorldEntityByIndex(CEntityIndex(1)));
}

// server.dll:0x3ae680 (192 B)
void CC_Ent_Script_Dump(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    const char* pszTarget = args[1];
    CBaseEntity* pEntity = nullptr;
    while ((pEntity = GetNextCommandEntity(pPlayer, pszTarget, pEntity)) != nullptr) {
        DumpEntityScriptScope(pEntity);
    }
}
