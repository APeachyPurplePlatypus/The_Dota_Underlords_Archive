#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa600e8 registers TE_DustId (420), cached at 0xa600fa.
extern INetworkMessageInternal* g_pDustEvent; // server.dll:0x12be020

// src: RTTI CTEDust, server.dll:0xa5eaa0
class CTEDust : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEDust m_Msg;
};

static_assert(offsetof(CTEDust, m_Msg) == 0x48, "dust payload");
static_assert(sizeof(CMsgTEDust) == 0x30, "TE_DustId message size");
