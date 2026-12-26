#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa670d8 registers TE_ImpactId (416), cached at 0xa670ea.
extern INetworkMessageInternal* g_pImpactEvent; // server.dll:0x12be108

// src: RTTI CTEImpact, server.dll:0xa65740
class CTEImpact : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEImpact m_Msg;
};

static_assert(offsetof(CTEImpact, m_Msg) == 0x48, "impact payload");
static_assert(sizeof(CMsgTEImpact) == 0x30, "TE_ImpactId message size");
