#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fc08 registers TE_BubbleTrailId (409), cached at 0xa5fc1a.
extern INetworkMessageInternal* g_pBubbleTrailEvent; // server.dll:0x12be008

// src: RTTI CTEBubbleTrail, server.dll:0xa5d2d0
class CTEBubbleTrail : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBubbleTrail m_Msg;
};

static_assert(offsetof(CTEBubbleTrail, m_Msg) == 0x48, "bubble trail payload");
static_assert(sizeof(CMsgTEBubbleTrail) == 0x38, "TE_BubbleTrailId message size");
