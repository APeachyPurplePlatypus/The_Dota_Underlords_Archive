#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa5fa68 registers TE_BSPDecalId (407), cached at 0xa5fa7a.
extern INetworkMessageInternal* g_pBSPDecalEvent; // server.dll:0x12be088

// src: RTTI CTEBSPDecal, server.dll:0xa5ca40
class CTEBSPDecal : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEBSPDecal m_Msg;
};

static_assert(offsetof(CTEBSPDecal, m_Msg) == 0x48, "BSP decal payload");
static_assert(sizeof(CMsgTEBSPDecal) == 0x38, "TE_BSPDecalId message size");
