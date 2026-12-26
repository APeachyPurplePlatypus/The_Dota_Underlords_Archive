#pragma once

#include "source2/loopmodegame.h"
#include "source2/protobuf_binding.h"
#include "te.pb.h"
#include "source2/interfaces/igameeventsystem.h"

// src: server.dll:0xa5f7f8 registers TE_BeamPointsId (404) with size 0x30.
extern INetworkMessageInternal* g_pBeamPointsEvent; // server.dll:0x12be0a0

// src: RTTI CTEBeamPoints, server.dll:0xa5b450
class CTEBeamPoints : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBeamPoints m_Msg;
};

static_assert(offsetof(CTEBeamPoints, m_Msg) == 0x48, "beam points payload");
static_assert(sizeof(CMsgTEBeamPoints) == 0x30, "TE_BeamPointsId message size");
