#include "source2/server_te_beam_points.h"

// src: server.dll:0x12be080 cached TE_ArmorRicochet network message internal.
extern INetworkMessageInternal* g_pArmorRicochetEvent;

// src: RTTI CTEArmorRicochet, server.dll:0xa59c00
class CTEArmorRicochet : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEArmorRicochet m_Msg;
};
static_assert(offsetof(CTEArmorRicochet, m_Msg) == 0x48, "armor ricochet payload offset");
static_assert(sizeof(CMsgTEArmorRicochet) == 0x28, "TE_ArmorRicochet message size");

// src: RTTI CTEArmorRicochet::Dispatch, server.dll:0xa59c00
void CTEArmorRicochet::Dispatch(IRecipientFilter* pFilter) {
    auto* pNetwork = g_pNetworkMessages;
    auto* pEvents = g_pGameEventSystem;
    auto* pMessage = g_pArmorRicochetEvent;
    pNetwork->PrepareNetworkMessage(pMessage);
    pEvents->PostEventAbstract(-1, false, pFilter, pMessage, &m_Msg, sizeof(m_Msg));
}
