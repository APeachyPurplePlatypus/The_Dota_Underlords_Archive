#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5f658 registers TE_BeamEntPointId (402), cached at 0xa5f66a.
extern INetworkMessageInternal* g_pBeamEntPointEvent; // server.dll:0x12be078

// src: RTTI CTEBeamEntPoint, server.dll:0xa59f90
class CTEBeamEntPoint : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBeamEntPoint m_Msg;
};

static_assert(offsetof(CTEBeamEntPoint, m_Msg) == 0x48, "entity-to-point beam payload");
static_assert(sizeof(CMsgTEBeamEntPoint) == 0x38, "TE_BeamEntPointId message size");
