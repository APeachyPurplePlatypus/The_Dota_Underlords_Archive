#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa67758 registers TE_WorldDecalId (411), cached at 0xa6776a.
extern INetworkMessageInternal* g_pWorldDecalEvent; // server.dll:0x12be138

// src: RTTI CTEWorldDecal, server.dll:0xa66ce0
class CTEWorldDecal : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEWorldDecal m_Msg;
};

static_assert(offsetof(CTEWorldDecal, m_Msg) == 0x48, "world decal payload");
static_assert(sizeof(CMsgTEWorldDecal) == 0x30, "TE_WorldDecalId message size");
