#pragma once
// Party manager singleton of client.dll game code and the party convar the party panel sets (worker p10).
#include <stddef.h>
#include <stdint.h>
#include "w220_convar.h"

// src: client.dll:0xf8230 returns the function-local static instance (data client.dll:0x1194240; no RTTI: the class has
//      no virtuals).  guess: class and accessor names (the object owns the party state the GC party jobs update:
//      CStartFindingPartyMatchJob client.dll:0xf7c80 calls the same accessor).
class CDACPartyManager {
public:
    void AcceptPartyInvite(uint64_t ulPartyID); // src: client.dll:0xff640 (str "Accept Party Invite - In Party") guess: name

    // guess: name. Logs on to Steam; the code is the one from the mail or from the authenticator. Pending instead of OK:
    // the logon itself has only started. src: expanded in client.dll:0x1d09c0 and 0x1d0bb0
    int LogOnToSteam(const char* pszUsername, const char* pszPassword, const char* pszCode);

    uint8_t m_Opaque00[0x39]; // +0x00..+0x39 // RULE-EXCEPTION: filler-member, opaque party state before m_bEmailCode
    bool m_bEmailCode;        // +0x39 guess: name (selects the argument of the engine's logon that gets the code)
    bool m_bReconnecting;     // +0x3a guess: name (set once by CDAC_UI_Main::OnSteamReconnect, client.dll:0x17c900)
    uint8_t m_Opaque3b[0x9];  // +0x3b..+0x44 // RULE-EXCEPTION: filler-member, opaque party state before m_eRestartState
    int32_t m_eRestartState;  // +0x44 guess: name (1: a new game starts when the dashboard comes back, client.dll:0x17c435)
};
static_assert(offsetof(CDACPartyManager, m_bReconnecting) == 0x3a, "CDACPartyManager::m_bReconnecting");
CDACPartyManager* GetDACPartyManager(); // src: client.dll:0xf8230

// src: convar "hide_party_code" (shipped machine_convars.vcfg); the object is at client.dll:0x114a9b0, its IConVar
//      base at 0x114a9e0 is what CDAC_UI_Party::OnShowPartyCode (0x1a7ce0) passes to ConVar::SetValue(int).
//      guess: binding of this object to that convar name (the only party-code convar of the module).
extern ConVar hide_party_code; // src: client.dll:0x114a9b0
