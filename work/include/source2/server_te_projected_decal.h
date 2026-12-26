#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa674e8 registers TE_ProjectedDecalId (425), cached at 0xa674fa.
extern INetworkMessageInternal* g_pProjectedDecalEvent; // server.dll:0x12be118

// src: RTTI CTEProjectedDecal, server.dll:0xa66420
class CTEProjectedDecal : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEProjectedDecal m_Msg;
};

static_assert(offsetof(CTEProjectedDecal, m_Msg) == 0x48, "projected decal payload");
static_assert(sizeof(CMsgTEProjectedDecal) == 0x30, "TE_ProjectedDecalId message size");
