// game/server/logicrelay.cpp (client copy of the class)
// src: str "InputCancelPending" (the class data description names the handler); Source SDK 2013
//      CLogicRelay::InputCancelPending: `g_EventQueue.CancelEvents( this ); m_bWaitForRefire = false;`.
// client.dll:0x736fd0 (37 B)
#include "source2/client_logic_relay.h"

//-----------------------------------------------------------------------------
// Purpose: Cancels any I/O events in the queue that were fired by us.
//-----------------------------------------------------------------------------
void CLogicRelay::InputCancelPending(inputdata_t& inputdata) {
    g_pEntitySystem->CancelEvents(this);

    // Stop waiting; allow another Trigger.
    m_bWaitForRefire = false;
}
