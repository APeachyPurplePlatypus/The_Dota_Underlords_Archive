#pragma once
// src: schema C_DACGameRulesProxy::m_pGameRules (client.dll); the object behind g_pGameRules (client.dll:0x118eac0)
#include <stddef.h>
#include "client_game_rules.h"

// guess: the direct base; the classes between the two are not declared here
class C_DACGameRules : public C_GameRules {
public:
    uint8_t m_Opaque8[0xf8]; // +0x008..+0x100 // RULE-EXCEPTION: filler-member, not read by the recorded functions
    bool m_bUnk100;          // +0x100 set: no match intro (client.dll:0x15c844)
};
static_assert(offsetof(C_DACGameRules, m_bUnk100) == 0x100, "C_DACGameRules::m_bUnk100");
