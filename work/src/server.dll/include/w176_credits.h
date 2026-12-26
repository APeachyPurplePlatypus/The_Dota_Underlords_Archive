#pragma once
// src: RTTI (.?AVCCredits@@ in server.dll); schema (work/schemas/server.dll.json: CCredits sizeof 0x470,
//      base CPointEntity 0x440: m_OnCreditsDone +0x440, m_bRolledOutroCredits +0x468, m_flLogoLength +0x46c);
//      str "env_credits", "creditsdone".
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "w176_entity_io.h"
#include "../../../include/source2/client_command_args.h"

class CCredits : public CPointEntity {
public:
    CEntityIOOutput m_OnCreditsDone;  // +0x440
    bool m_bRolledOutroCredits;       // +0x468
    float m_flLogoLength;             // +0x46c
};
static_assert(offsetof(CCredits, m_OnCreditsDone) == 0x440, "CCredits::m_OnCreditsDone");
static_assert(offsetof(CCredits, m_flLogoLength) == 0x46c, "CCredits::m_flLogoLength");
static_assert(sizeof(CCredits) == 0x470, "CCredits size");

void CreditsDone_f(const CCommandContext& context, const CCommand& args); // server.dll:0x82f270 ("creditsdone")
