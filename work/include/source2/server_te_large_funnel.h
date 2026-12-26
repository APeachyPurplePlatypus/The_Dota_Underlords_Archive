#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa671a8 registers TE_LargeFunnelId (421), cached at 0xa671ba.
extern INetworkMessageInternal* g_pLargeFunnelEvent; // server.dll:0x12be100

// src: RTTI CTELargeFunnel, server.dll:0xa658a0
class CTELargeFunnel : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTELargeFunnel m_Msg;
};

static_assert(offsetof(CTELargeFunnel, m_Msg) == 0x48, "large funnel payload");
static_assert(sizeof(CMsgTELargeFunnel) == 0x28, "TE_LargeFunnelId message size");
