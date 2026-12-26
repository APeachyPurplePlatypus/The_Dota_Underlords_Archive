#include "source2/server_te_beam_points.h"

// src: server.dll:0x12be110 cached TE_Smoke network message internal.
extern INetworkMessageInternal* g_pSmokeEvent;

// src: RTTI CTESmoke, server.dll:0xa667a0
class CTESmoke : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTESmoke m_Msg;
};
static_assert(offsetof(CTESmoke, m_Msg) == 0x48, "smoke payload offset");
static_assert(sizeof(CMsgTESmoke) == 0x28, "TE_Smoke message size");

// src: RTTI CTESmoke::Dispatch, server.dll:0xa667a0
void CTESmoke::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pSmokeEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
