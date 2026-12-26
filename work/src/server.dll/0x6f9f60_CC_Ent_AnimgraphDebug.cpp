// src: str "ent_animgraph_debug" (command registration server.dll:0x61590), "Animgraph debugging entity '%s' (class='%s', index='%d')\n"
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

CBaseEntity* GetNextCommandEntity(CBasePlayer* pPlayer, const char* name, CBaseEntity* ent); // src: server.dll:0x790ad0

struct AnimGraphDebugEntityVar { // guess: name; the console variable that holds the entity to debug
    void SetValue(int nValue);   // src: server.dll:0xbdc3d0
};
extern AnimGraphDebugEntityVar g_AnimGraphDebugEntity; // guess: name; src: server.dll:0x127b9c0

// The schema class of an entity's network class. guess: names; only the class name is read
struct EntitySchemaClass_t {
    void* m_pReserved;
    const char* m_pszName; // +0x08
};
struct EntityClassInfo_t {
    void* m_pReserved[6];
    EntitySchemaClass_t* m_pSchemaClass; // +0x30
};

inline const char* EntityTargetName(const CBaseEntity* pEntity) { return pEntity->m_pEntity->m_name ? pEntity->m_pEntity->m_name : ""; }

// The player of the listen server is looked up in one step. guess: name; public Source SDK util.cpp UTIL_GetListenServerHost
inline CBasePlayer* ListenServerPlayer() {
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1)
        return nullptr;
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, 1);
    return ToBasePlayer(pIdentity ? pIdentity->m_pInstance : nullptr);
}

// server.dll:0x6f9f60 (294 B)
void CC_Ent_AnimgraphDebug(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CBasePlayer* pPlayer = ListenServerPlayer();

    CBaseEntity* pEntity = GetNextCommandEntity(pPlayer, pszName, nullptr);
    while (pEntity) {
        const EntityClassInfo_t* pClass = static_cast<const EntityClassInfo_t*>(pEntity->m_pEntity->m_pClass);
        DevMsg("Animgraph debugging entity '%s' (class='%s', index='%d')\n", EntityTargetName(pEntity),
               pClass->m_pSchemaClass->m_pszName, pEntity->GetEntityIndex().Get());
        g_AnimGraphDebugEntity.SetValue(pEntity->GetEntityIndex().Get());
        pEntity = GetNextCommandEntity(pPlayer, pszName, pEntity);
    }
}
