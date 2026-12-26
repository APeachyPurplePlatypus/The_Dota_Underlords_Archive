// src: command registration client.dll (cl_ent_text256); public Source SDK
//      game/server/baseentity.cpp CC_Ent_Text; sibling of 0x2af470_CC_ClEnt_DebugBits.cpp.
// guess: function name CC_ClEntText256.
#include "source2/client_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/interfaces/ivengineclient2.h"

// src: interface table "Source2EngineToClient001" @ client.dll:0x111bea8; guess: name
extern IVEngineClient2* g_pEngineToClient;

// src: public Source SDK baseentity.h debug overlay bits
enum DebugOverlayBits_t : uint64_t {
    OVERLAY_TEXT_BIT = 0x1,
};

// src: public Source SDK SetDebugBits; client.dll:0x2ae660
void SetDebugBits(C_BasePlayer* pPlayer, const char* name, uint64_t bit, float flRadius = 0.0f); // guess: flRadius

// client.dll:0x2af7e0 (221 B): cl_ent_text256
void CC_ClEntText256(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_TEXT_BIT, 256.0f);
}
