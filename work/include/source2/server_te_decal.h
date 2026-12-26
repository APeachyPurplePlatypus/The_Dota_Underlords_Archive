#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fcd8 registers TE_DecalId (410), cached at 0xa5fcea.
extern INetworkMessageInternal* g_pDecalEvent; // server.dll:0x12be000

// src: RTTI CTEDecal, server.dll:0xa5d6a0
class CTEDecal : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEDecal m_Msg;
};

static_assert(offsetof(CTEDecal, m_Msg) == 0x48, "decal payload");
static_assert(sizeof(CMsgTEDecal) == 0x38, "TE_DecalId message size");
