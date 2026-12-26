// src: str "script_reload", "Reload scripts" (command registration server.dll:0x580fd), "Scripting disabled or no server running\n"
#include "source2/server_entity_iteration.h"
#include "source2/vscript_concmd_g13.h"

// guess: names. The interface at server.dll:0x12a9770; only the called slot is known.
class IScriptManager {
public:
    virtual void SmSlot0(); virtual void SmSlot1(); virtual void SmSlot2(); virtual void SmSlot3();
    virtual void SmSlot4(); virtual void SmSlot5(); virtual void SmSlot6(); virtual void SmSlot7();
    virtual void SmSlot8(); virtual void SmSlot9(); virtual void SmSlot10();
    virtual void ReloadScripts(); // slot 11 (+0x58)
};
extern IScriptManager* g_pScriptManager; // src: server.dll:0x12a9770

// server.dll:0x40da10
void CC_ScriptReload(const CCommandContext& context, const CCommand& args) {
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        return;
    }
    g_pVScriptVM->ClearTypeMap();
    g_pScriptManager->ReloadScripts();
    for (CBaseEntity* pEntity = NextEnt(nullptr); pEntity != nullptr; pEntity = NextEnt(pEntity))
        pEntity->EntSlot24(); // the entity's private scripts run again (CEntityInstance body server.dll:0xb19b90)
}
