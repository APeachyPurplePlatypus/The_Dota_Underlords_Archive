#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5f728 selects TE_BeamEntsId (403), cached at 0xa5f73a.
extern INetworkMessageInternal* g_pBeamEntsEvent; // server.dll:0x12be070

// src: RTTI CTEBeamEnts, server.dll:0xa5ac70
class CTEBeamEnts : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBeamEnts m_Msg;
};

static_assert(offsetof(CTEBeamEnts, m_Msg) == 0x48, "beam entities payload");
static_assert(sizeof(CMsgTEBeamEnts) == 0x28, "TE_BeamEntsId message size");
