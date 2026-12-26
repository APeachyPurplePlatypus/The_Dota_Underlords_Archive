#include "source2/server_te_beam_ring.h"

// src: guess - post the beam ring effect to the supplied recipients.
void CTEBeamRing::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pBeamRingEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
