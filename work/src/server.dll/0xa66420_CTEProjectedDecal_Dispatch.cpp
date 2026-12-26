#include "source2/server_te_projected_decal.h"

// src: guess - post the projected decal effect to the supplied recipients.
void CTEProjectedDecal::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pProjectedDecalEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
