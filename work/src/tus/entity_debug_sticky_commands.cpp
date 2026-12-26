// src: str "ent_text_sticky_dump" (console command, server.dll:0x3efbb0, client.dll:0x2afe70, 196 B each); str "ENT TEXT STICKY NAMES\n"
#include "source2/entity_debug_game_system.h"
#include "source2/tier1/convar.h"

extern int LOG_ENTITY_SYSTEM; // src: server.dll:0x1253a4c, client.dll:0x111b278; registered as "Entity System" (server.dll:0x93020)

// guess: name, after the command
void CC_Ent_TextStickyDump(const CCommandContext& context, const CCommand& args) {
    CEntityDebugGameSystem* pDebugSystem = g_pEntityDebugGameSystem;
    if (!pDebugSystem)
        return;

    if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_WARNING))
        LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_WARNING, "ENT TEXT STICKY NAMES\n");
    for (int i = 0; i < pDebugSystem->m_StickyTextNames.Count(); ++i) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_WARNING))
            LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_WARNING, "%s\n", pDebugSystem->m_StickyTextNames[i].Get());
    }
}
