#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa60018 registers TE_FizzId (413), cached at 0xa6002a.
extern INetworkMessageInternal* g_pFizzEvent; // server.dll:0x12be028

// src: RTTI CTEFizz, server.dll:0xa5e970
class CTEFizz : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEFizz m_Msg;
};

static_assert(offsetof(CTEFizz, m_Msg) == 0x48, "fizz payload");
static_assert(sizeof(CMsgTEFizz) == 0x28, "TE_FizzId message size");
