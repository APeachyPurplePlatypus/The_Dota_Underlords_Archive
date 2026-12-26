// src: RTTI (.?AVCTriggerToggleSave@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_toggle_save.h);
//      str ("autosave\n");
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerToggleSave methods (2 RVAs / 169 B):
//   Touch (0x97c520, 76 B)
//   Spawn (0x97c4c0, 93 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_toggle_save.h"

// server.dll:0x97c520 (76 B)
void CTriggerToggleSave::Touch(CBaseEntity* pOther) {
    if (!m_bDisabled && pOther->IsPlayer()) {
        IEngineServerToggleSave* pEngine = g_pToggleSaveEngineServer;
        m_bDisabled = true;
        pEngine->ServerCommand("autosave\n");
    }
}

// server.dll:0x97c4c0 (93 B)
void CTriggerToggleSave::Spawn(CEntityKeyValues* pKV) {
    Server_ToggleSaveBaseSpawn(this, pKV);
    if (g_pToggleSaveGameServer->IsMultiplayer()) {
        if (this) {
            Server_ToggleSaveRemoveEntity(g_pToggleSaveEntitySystem, this);
        }
    } else {
        Server_ToggleSaveInitTrigger(this, pKV);
    }
}
