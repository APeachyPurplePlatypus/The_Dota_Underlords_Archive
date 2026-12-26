#include "source2/server_te_beam_ent_point.h"

// src: guess - post the entity-to-point beam effect to the supplied recipients.
void CTEBeamEntPoint::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pBeamEntPointEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
