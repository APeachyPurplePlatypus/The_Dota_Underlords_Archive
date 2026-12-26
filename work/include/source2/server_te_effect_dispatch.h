#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fda8 registers TE_EffectDispatchId (400), cached at 0xa5fdba.
extern INetworkMessageInternal* g_pEffectDispatchEvent; // server.dll:0x12bdff8

// src: RTTI CTEEffectDispatch, server.dll:0xa5da60
class CTEEffectDispatch : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEEffectDispatch m_Msg;
};

static_assert(offsetof(CTEEffectDispatch, m_Msg) == 0x48, "effect dispatch payload");
static_assert(sizeof(CMsgTEEffectDispatch) == 0x20, "TE_EffectDispatchId message size");
