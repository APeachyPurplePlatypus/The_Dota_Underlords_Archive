// src: RTTI (.?AVCLogicGameEventListener@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_game_event_listener.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLogicGameEventListener method (1 RVA / 65 B):
//   Activate (0x8776d0, 65 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_game_event_listener.h"

// server.dll:0x8776d0 (65 B)
void CLogicGameEventListener::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    const char* pszEvent = m_iszGameEventName;
    if (pszEvent) {
        ILogicGameEventMgr* pMgr = g_pLogicGameEventMgr;
        ILogicGameEventListenerBase* pListener = this;
        pListener->m_bRegisteredForEvents = true;
        pMgr->AddListener(pListener, pszEvent, true);
    }
}
