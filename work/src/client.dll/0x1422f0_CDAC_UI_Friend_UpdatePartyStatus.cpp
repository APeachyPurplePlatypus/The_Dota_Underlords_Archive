// src: RTTI .?AVCDAC_UI_Friend@@ (called by its handlers client.dll:0x142050, 0x142070 and by 0x1420b0); str "#DAC_RP_IDLE",
//      "#DAC_RP_FINDING_MATCH", "InSameParty", "InSamePartyInvite", "StateFindingMatch", "StateInGame", "StateIdle"
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_friend.h"
#include "source2/client_dac_friend_registry.h"
#include "source2/client_dac_party.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

// guess: names of the four helpers. The same steps are expanded in the functions named at each.
// client.dll:0x1ab460, 0x1ab870, 0x1ab9c0, 0x1abb20, 0x645b90
static const CSODACParty_Member* FindPartyMember(const CSODACParty& party, uint32_t unAccountID) {
    for (const CSODACParty_Member& member : party.members()) {
        if (member.account_id() == unAccountID)
            return &member;
    }
    return nullptr;
}

// client.dll:0x1ab460
static const CSODACParty_Invite* FindPartyInvite(const CSODACParty& party, uint32_t unAccountID) {
    for (const CSODACParty_Invite& invite : party.invites()) {
        if (invite.account_id() == unAccountID)
            return &invite;
    }
    return nullptr;
}

// client.dll:0x144540 (null test, then the members)
static bool IsInParty(const CDACParty* pParty, const CSteamID& steamID) {
    if (pParty)
        return FindPartyMember(pParty->Obj(), steamID.GetAccountID()) != nullptr;
    return false;
}

// client.dll:0x144540 (the invites after the members)
static bool IsInvitedToParty(const CDACParty* pParty, const CSteamID& steamID) {
    if (pParty)
        return FindPartyInvite(pParty->Obj(), steamID.GetAccountID()) != nullptr;
    return false;
}

// client.dll:0x1422f0 (422 B)
void CDAC_UI_Friend::UpdatePartyStatus() {
    bool bFindingMatch = false;
    bool bIdle = false;
    const SteamFriendRecord_t* pFriend = g_SteamFriendRegistry.FindFriend(m_steamID);
    const char* pszStatus = pFriend ? pFriend->m_strStatus.Get() : "";
    if (V_stricmp_fast(pszStatus, "#DAC_RP_IDLE") == 0)
        bIdle = true;
    else if (V_stricmp_fast(pszStatus, "#DAC_RP_FINDING_MATCH") == 0)
        bFindingMatch = true;

    const CDACParty* pParty = g_pDACParty;
    m_pPanel->SetHasClass("InSameParty", IsInParty(pParty, m_steamID));
    m_pPanel->SetHasClass("InSamePartyInvite", IsInvitedToParty(pParty, m_steamID));
    m_pPanel->SetHasClass("StateFindingMatch", bFindingMatch);
    m_pPanel->SetHasClass("StateInGame", false);
    m_pPanel->SetHasClass("StateIdle", bIdle);
}
