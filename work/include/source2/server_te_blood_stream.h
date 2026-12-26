#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5f998 registers TE_BloodStreamId (418), cached at 0xa5f9aa.
extern INetworkMessageInternal* g_pBloodStreamEvent; // server.dll:0x12be090

// src: RTTI CTEBloodStream, server.dll:0xa5c650
class CTEBloodStream : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBloodStream m_Msg;
};

static_assert(offsetof(CTEBloodStream, m_Msg) == 0x48, "blood stream payload");
static_assert(sizeof(CMsgTEBloodStream) == 0x30, "TE_BloodStreamId message size");
