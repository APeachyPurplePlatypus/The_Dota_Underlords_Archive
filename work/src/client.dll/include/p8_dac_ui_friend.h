#pragma once
// CDAC_UI_Friend (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (included for the registration helpers): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p5_dac_ui_panels.h"
#include "../../../include/source2/steamclientpublic.h"
#include "../../../include/source2/client_dac_avatarimage.h" // CDAC_UI_UserControl (the base class: m_steamID +0x20, SetSteamID slot 79)

extern panorama::CPanoramaSymbol g_Event_DACFriendStatusChanged; // src: client.dll:0x10b2320
extern panorama::CPanoramaSymbol g_Event_DACPartyUpdated; // src: client.dll:0x10aecb8
extern panorama::CPanoramaSymbol g_Event_DACPartyLeft; // src: client.dll:0x10aecb4
extern panorama::CPanoramaSymbol g_Event_DACPartyJoined; // src: client.dll:0x10aecb0

// src: RTTI .?AVCDAC_UI_Friend@@ (vtable client.dll:0xd2a278), constructor 0x141dd0, factory 0x141d40 (0x58 bytes)
class CDAC_UI_Friend : public CDAC_UI_UserControl {
public:
    CDAC_UI_Friend(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x141dd0

    virtual bool SetSteamID(const CSteamID& steamID) override; // src: client.dll:0x142080
    void UpdateFriend();                                       // src: client.dll:0x1420b0 guess: name (refresh from m_steamID)

    void UpdatePartyStatus();                      // src: client.dll:0x1422f0 guess: name (looks m_steamID up in the party data 0x10af210)
    bool OnFriendStatusChanged(CSteamID steamID);  // src: client.dll:0x142050 (the event carries the friend's id: `cmp rdx,[rcx+0x20]`)
    bool OnPartyChanged();                         // src: client.dll:0x142070 (DACPartyUpdated, DACPartyLeft, DACPartyJoined)

    panorama::CPanel2D* m_pFriendAvatarImage;   // +0x28 child "FriendAvatarImage"
    panorama::CPanel2D* m_pFriendName;          // +0x30 child "FriendName"
    panorama::CPanel2D* m_pFriendNickname;      // +0x38 child "FriendNickname"
    panorama::CPanel2D* m_pFriendRichPresence;  // +0x40 child "FriendRichPresence"
    panorama::CPanel2D* m_pEmptyPanel;          // +0x48 child "EmptyPanel"
    int32_t m_nPartyState;                      // +0x50 guess: name (zero by default)
};
static_assert(offsetof(CDAC_UI_Friend, m_nPartyState) == 0x50, "CDAC_UI_Friend layout");
static_assert(sizeof(CDAC_UI_Friend) == 0x58, "CDAC_UI_Friend size");
