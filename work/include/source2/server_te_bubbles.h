#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fb38 registers TE_BubblesId (408), cached at 0xa5fb4a.
extern INetworkMessageInternal* g_pBubblesEvent; // server.dll:0x12be010

// src: RTTI CTEBubbles, server.dll:0xa5cf00
class CTEBubbles : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBubbles m_Msg;
};

static_assert(offsetof(CTEBubbles, m_Msg) == 0x48, "bubbles payload");
static_assert(sizeof(CMsgTEBubbles) == 0x38, "TE_BubblesId message size");
