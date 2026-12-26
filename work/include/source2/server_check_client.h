#pragma once
// src: public Source SDK game/server/util.cpp CCheckClient and UTIL_FindClientInPVS; layout from its factory (server.dll:0x98d5b0,
//      work/src/server.dll/0x98d5b0_CCheckClientFactory.cpp) and server.dll:0x98bab0, 0x971820.
#include "entity_common.h"
#include "server_entity_handle_lookup.h"
#include "server_pvs_manager.h"

// src: RTTI .?AVCCheckClient@@ (vtable server.dll:0xf85ae8); public Source SDK util.cpp
class CCheckClient : public CAutoGameSystem {
public:
    void SetGameSystemGlobal(IGameSystem* pSystem) override; // slot 35

    bool m_bPVSValid;         // +0x10 guess: name
    uint8_t m_PVS[512];       // +0x11 the buffer of m_ClientPVS; guess: name
    PVSInfo_t m_ClientPVS;    // +0x218 guess: name
    CBaseHandle m_hClient;    // +0x230 guess: name (public Source SDK m_pClient)
    CBaseHandle m_hNextClient; // +0x234 guess: name; written by 0x98b8e0
    int m_nNextCheckTick;     // +0x238 guess: name
};
static_assert(offsetof(CCheckClient, m_ClientPVS) == 0x218, "CCheckClient::m_ClientPVS");
static_assert(offsetof(CCheckClient, m_hClient) == 0x230, "CCheckClient::m_hClient");
static_assert(sizeof(CCheckClient) == 0x240, "CCheckClient size");
extern CCheckClient* g_pCheckClient; // src: server.dll:0x12bbe90
