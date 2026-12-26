#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa67688 selects TE_SparksId (422), cached at 0xa6769a.
extern INetworkMessageInternal* g_pSparksEvent; // server.dll:0x12be140

// src: RTTI CTESparks, server.dll:0xa668f0
class CTESparks : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTESparks m_Msg;
};

static_assert(offsetof(CTESparks, m_Msg) == 0x48, "sparks payload");
static_assert(sizeof(CMsgTESparks) == 0x30, "TE_SparksId message size");
