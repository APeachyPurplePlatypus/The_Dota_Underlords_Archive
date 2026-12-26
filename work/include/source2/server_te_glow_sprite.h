#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa60288 registers TE_GlowSpriteId (415), cached at 0xa6029a.
extern INetworkMessageInternal* g_pGlowSpriteEvent; // server.dll:0x12be048

// src: RTTI CTEGlowSprite, server.dll:0xa5f3f0
class CTEGlowSprite : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEGlowSprite m_Msg;
};

static_assert(offsetof(CTEGlowSprite, m_Msg) == 0x48, "glow sprite payload");
static_assert(sizeof(CMsgTEGlowSprite) == 0x30, "TE_GlowSpriteId message size");
