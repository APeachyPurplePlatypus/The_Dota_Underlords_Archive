#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa601b8 registers TE_ShatterSurfaceId (414), cached at 0xa601ca.
extern INetworkMessageInternal* g_pShatterSurfaceEvent; // server.dll:0x12be018

// src: RTTI CTEShatterSurface, server.dll:0xa5ee60
class CTEShatterSurface : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEShatterSurface m_Msg;
};

static_assert(offsetof(CTEShatterSurface, m_Msg) == 0x48, "shatter surface payload");
static_assert(sizeof(CMsgTEShatterSurface) == 0x50, "TE_ShatterSurfaceId message size");
