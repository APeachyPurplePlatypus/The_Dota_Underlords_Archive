// src: RTTI .?AVCGameConfiguration@@ (vtable server.dll:0xe26d08, slot 21, 524 B);
//      str "SV:  PreservePlayerNetworkables(%d)\n", "Base_CmdKeyValues";
//      client counterpart: client.dll:0x292f90.
#include "source2/entity_common.h"
#include "source2/game_configuration.h"
#include "source2/game_session_configuration.h"

extern int LOG_LOOPMODE_GAME; // src: server.dll:0x127ebec

bool CGameConfiguration::SetGameInfo(GameSessionConfiguration_t* pConfig) {
    if (LoggingSystem_IsChannelEnabled(LOG_LOOPMODE_GAME, static_cast<LoggingSeverity_t>(0))) {
        LoggingSystem_Log(LOG_LOOPMODE_GAME, static_cast<LoggingSeverity_t>(0),
                          "SV:  PreservePlayerNetworkables(%d)\n", pConfig->max_clients());
    }
    g_pEntitySystem->m_EntityList.PreservePlayerNetworkables(pConfig->max_clients());
    g_pEntitySystem->ClearEventQueue();
    if (m_pBaseKeyValues) {
        delete m_pBaseKeyValues;
    }
    if (!pConfig->GetKeyValues()) {
        m_pBaseKeyValues = new KeyValues("");
    } else {
        m_pBaseKeyValues = pConfig->GetKeyValues()->MakeCopy();
    }
    return true;
}
