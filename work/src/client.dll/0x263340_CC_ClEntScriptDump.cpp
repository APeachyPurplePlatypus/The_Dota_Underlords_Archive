// src: str "cl_ent_script_dump", "Dumps the names and values of this entity's script scope to the console" (command registration,
//      client.dll:0x21950); public Source SDK game/server/vscript_server.cpp CC_Ent_Script_Dump
#include "source2/client_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/interfaces/ivengineclient2.h"

void DumpEntityScriptScope(C_BaseEntity* pEntity); // guess: name; client.dll:0xa67900

// client.dll:0x263340
void CC_ClEntScriptDump(const CCommandContext& context, const CCommand& args) {
    CEntityIndex nPlayerIndex = g_pEngineClient->GetLocalPlayer(context.m_nPlayerSlot);
    C_BasePlayer* pPlayer = UTIL_PlayerByIndex(nPlayerIndex);
    const char* pszName = args[1];
    C_BaseEntity* pEntity = nullptr;
    while ((pEntity = GetNextCommandEntity(pPlayer, pszName, pEntity)) != nullptr)
        DumpEntityScriptScope(pEntity);
}
