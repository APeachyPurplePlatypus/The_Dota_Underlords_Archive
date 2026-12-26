#include "source2/server_te_shatter_surface.h"

// src: guess - post the shatter surface effect to the supplied recipients.
void CTEShatterSurface::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pShatterSurfaceEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
