#pragma once

#include "source2/server_te_beam_points.h"

// src: server.dll:0xa67278 registers TE_MuzzleFlashId (417), cached at 0xa6728a.
extern INetworkMessageInternal* g_pMuzzleFlashEvent; // server.dll:0x12be0f8

// src: RTTI CTEMuzzleFlash, server.dll:0xa659f0
class CTEMuzzleFlash : public CBaseTempEntityListNode {
public:
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEMuzzleFlash m_Msg;
};

static_assert(offsetof(CTEMuzzleFlash, m_Msg) == 0x48, "muzzle flash payload");
static_assert(sizeof(CMsgTEMuzzleFlash) == 0x30, "TE_MuzzleFlashId message size");
