#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5f8c8 registers TE_BeamRingId (405), cached at 0xa5f8da.
extern INetworkMessageInternal* g_pBeamRingEvent; // server.dll:0x12be098

// src: RTTI CTEBeamRing, server.dll:0xa5be00
class CTEBeamRing : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBeamRing m_Msg;
};

static_assert(offsetof(CTEBeamRing, m_Msg) == 0x48, "beam ring payload");
static_assert(sizeof(CMsgTEBeamRing) == 0x28, "TE_BeamRingId message size");
