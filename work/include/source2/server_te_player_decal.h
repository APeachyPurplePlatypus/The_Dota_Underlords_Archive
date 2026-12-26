#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa67418 registers TE_PlayerDecalId (424), cached at 0xa6742a.
extern INetworkMessageInternal* g_pPlayerDecalEvent; // server.dll:0x12be120

// src: RTTI CTEPlayerDecal, server.dll:0xa662d0
class CTEPlayerDecal : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEPlayerDecal m_Msg;
};

static_assert(offsetof(CTEPlayerDecal, m_Msg) == 0x48, "player decal payload");
static_assert(sizeof(CMsgTEPlayerDecal) == 0x28, "TE_PlayerDecalId message size");
