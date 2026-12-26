// src: RTTI CLogicGameEventListener; schema CLogicGameEventListener::m_bEnabled (+0x488)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics-
// Real CLogicGameEventListener from work/include/source2 (server_logic_game_event_listener.h).
// guess: input-handler names; the shipped bodies flip the networked enable flag and notify.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_game_event_listener.h"

// server.dll:0x8778d0 (57 B)
void CLogicGameEventListener_SetEnabled(CLogicGameEventListener* pListener) {
    if (pListener->m_bEnabled != true) {
        pListener->NetworkStateChanged(offsetof(CLogicGameEventListener, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        pListener->m_bEnabled = true;
    }
}

// server.dll:0x877910 (57 B)
void CLogicGameEventListener_SetDisabled(CLogicGameEventListener* pListener) {
    if (pListener->m_bEnabled != false) {
        pListener->NetworkStateChanged(offsetof(CLogicGameEventListener, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        pListener->m_bEnabled = false;
    }
}
