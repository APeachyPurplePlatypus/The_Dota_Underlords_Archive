#pragma once
// CDAC_UI_Party (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (registration helpers: p8_event_registration.h): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p8_event_registration.h"

extern panorama::CPanoramaSymbol g_Event_DACPartyJoined; // src: client.dll:0x10aecb0
extern panorama::CPanoramaSymbol g_Event_DACPartyUpdated; // src: client.dll:0x10aecb8
extern panorama::CPanoramaSymbol g_Event_DACPartyLeft; // src: client.dll:0x10aecb4
extern panorama::CPanoramaSymbol g_Event_DACPartyInviteUpdated; // src: client.dll:0x10aec94
extern panorama::CPanoramaSymbol g_Event_DACPartyInvited; // src: client.dll:0x10aec90
extern panorama::CPanoramaSymbol g_Event_DACPartyOpenParty; // src: client.dll:0x10a90c4
extern panorama::CPanoramaSymbol g_Event_DACPartyCloseParty; // src: client.dll:0x10a90c8
extern panorama::CPanoramaSymbol g_Event_DACPartyInviteUsers; // src: client.dll:0x10a90c0
extern panorama::CPanoramaSymbol g_Event_DACCopyPartyCode; // src: client.dll:0x10a90cc
extern panorama::CPanoramaSymbol g_Event_DACShowPartyCode; // src: client.dll:0x10a90d0
extern panorama::CPanoramaSymbol g_Event_DACPartyAcceptInvite; // src: client.dll:0x10a9010
extern panorama::CPanoramaSymbol g_Event_DACPartyRefresh; // src: client.dll:0x10a900c
extern panorama::CPanoramaSymbol g_Event_DACCreatePartyPreMatchDetails; // src: client.dll:0x10a8fec
extern panorama::CPanoramaSymbol g_Event_DACCreateParty; // src: client.dll:0x10a8ff0
extern panorama::CPanoramaSymbol g_Event_DACJoinPartyCode; // src: client.dll:0x10a8ff4
extern panorama::CPanoramaSymbol g_Event_DACPartyCancelMM; // src: client.dll:0x10a9008
extern panorama::CPanoramaSymbol g_Event_DACPartyTeamRename; // src: client.dll:0x10a8ff8

// src: RTTI .?AVCDAC_UI_Party@@ (vtable client.dll:0xd35b70), constructor 0x1a5f40, factory 0x1a5eb0 (0x30 bytes)
class CDAC_UI_Party : public panorama::CPanel2D {
public:
    CDAC_UI_Party(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1a5f40
    virtual ~CDAC_UI_Party() {}

    bool OnPartyJoined(); // src: client.dll:0x1a7530 (0x1a7530 is one folded body shared by five handlers)
    bool OnPartyUpdated(); // src: client.dll:0x1a7530
    bool OnPartyLeft(); // src: client.dll:0x1a7530
    bool OnPartyInviteUpdated(); // src: client.dll:0x1a7530
    bool OnPartyInvited(); // src: client.dll:0x1a7540
    bool OnPartyOpenParty(); // src: client.dll:0x1a7f50
    bool OnPartyCloseParty(); // src: client.dll:0x1a7ff0
    bool OnPartyInviteUsers(); // src: client.dll:0x1a7d10
    bool OnCopyPartyCode(); // src: client.dll:0x1a7bd0
    bool OnShowPartyCode(bool bShow); // src: client.dll:0x1a7ce0 (one event argument)
    bool OnPartyAcceptInvite(uint64_t ulPartyID); // src: client.dll:0x1a7890 (one 64-bit event argument, passed on to client.dll:0xff640)
    bool OnPartyRefresh(); // src: client.dll:0x1a7530
    bool OnCreatePartyPreMatchDetails(); // src: client.dll:0x1a78d0
    bool OnJoinPartyCode(); // src: client.dll:0x1a7980
    bool OnPartyCancelMM(); // src: client.dll:0x17cb80
    bool OnPartyTeamRename(); // src: client.dll:0x1a8090

    void Refresh(); // src: client.dll:0x1a6c30 guess: name (called by every party event handler)

    panorama::CPanel2D* m_pMemberList; // +0x20 child "MemberList"
    panorama::CPanel2D* m_pInviteList; // +0x28 child "InviteList"
};
static_assert(offsetof(CDAC_UI_Party, m_pInviteList) == 0x28, "CDAC_UI_Party layout");
static_assert(sizeof(CDAC_UI_Party) == 0x30, "CDAC_UI_Party size");
