#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5ff48 registers TE_ExplosionId (419), cached at 0xa5ff5a.
extern INetworkMessageInternal* g_pExplosionEvent; // server.dll:0x12bbdd8

// src: RTTI CTEExplosion, server.dll:0xa5e650
class CTEExplosion : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEExplosion m_Msg;
};

static_assert(offsetof(CTEExplosion, m_Msg) == 0x48, "explosion payload");
static_assert(sizeof(CMsgTEExplosion) == 0x50, "TE_ExplosionId message size");
