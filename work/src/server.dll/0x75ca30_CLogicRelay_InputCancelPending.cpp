// game/server/logicrelay.cpp (server)
// src: str "InputCancelPending" (the class data description names the handler); Source SDK 2013
//      CLogicRelay::InputCancelPending: `g_EventQueue.CancelEvents( this ); m_bWaitForRefire = false;`.
// server.dll:0x75ca30 (37 B)
#include "source2/server_logic_relay.h"

//-----------------------------------------------------------------------------
// Purpose: Cancels any I/O events in the queue that were fired by us.
//-----------------------------------------------------------------------------
void CLogicRelay::InputCancelPending(inputdata_t& inputdata) {
    g_pEntitySystem->CancelEvents(this);

    // Stop waiting; allow another Trigger.
    m_bWaitForRefire = false;
}
