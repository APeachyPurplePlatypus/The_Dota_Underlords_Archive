#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fe78 registers TE_EnergySplashId (412), stored at 0xa5fe8a.
extern INetworkMessageInternal* g_pEnergySplashEvent; // server.dll:0x12be030

// src: RTTI CTEEnergySplash, server.dll:0xa5e2a0
class CTEEnergySplash : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEEnergySplash m_Msg;
};

static_assert(offsetof(CTEEnergySplash, m_Msg) == 0x48, "energy splash payload");
static_assert(sizeof(CMsgTEEnergySplash) == 0x30, "TE_EnergySplashId message size");
