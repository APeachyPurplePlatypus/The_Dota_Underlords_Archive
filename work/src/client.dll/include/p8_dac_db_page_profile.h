#pragma once
// CDAC_DB_Page_Profile (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (included for the registration helpers): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p5_dac_ui_panels.h"
#include "../../../include/source2/client_ui_page.h"

extern panorama::CPanoramaSymbol g_Event_DACProfileSelectTab; // src: client.dll:0x10a8810
extern panorama::CPanoramaSymbol g_Event_DACProfileBotMatchFilterChanged; // src: client.dll:0x10a8814
extern panorama::CPanoramaSymbol g_Event_DACProfileLoadMoreMatches; // src: client.dll:0x10a8818
extern panorama::CPanoramaSymbol g_Event_DACProfileShowMatchStats; // src: client.dll:0x10a881c
extern panorama::CPanoramaSymbol g_Event_DACProfileCloseMatchStats; // src: client.dll:0x10a8820
extern panorama::CPanoramaSymbol g_Event_DACPostGameScoreboardChangedPage; // src: client.dll:0x10a8804

// src: RTTI .?AVCDAC_DB_Page_Profile@@ (vtable client.dll:0xd13b98), constructor 0x0dde60, factory 0x0dd4a0 (0x48 bytes)
class CDAC_DB_Page_Profile : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Profile(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0dde60
    virtual ~CDAC_DB_Page_Profile();

    bool OnSelectTab(); // src: client.dll:0xe0000
    bool OnBotMatchFilterChanged(); // src: client.dll:0xe0080
    bool OnLoadMoreMatches(); // src: client.dll:0xe00f0
    bool OnShowMatchStats(); // src: client.dll:0xe03e0
    bool OnCloseMatchStats(); // src: client.dll:0xe0990
    bool OnPostGameScoreboardChangedPage(bool bMinimumPage, bool bMaximumPage); // src: client.dll:0xdc130 (two event arguments)

    void ShowLoadMore(bool bShow); // src: client.dll:0xdfed0, str "LoadMore"; guess: name

    panorama::CPanel2D* m_pMatchList; // +0x28 child "MatchList"
    panorama::CPanel2D* m_pPostGameScoreboard; // +0x30 child "PostGameScoreboard"
    int32_t m_nMatchPage;     // +0x38 guess: name (1 by default; read by the match-list loader)
    int32_t m_nMatchesShown;  // +0x3c guess: name (0 by default; change-tracked by the match-list refresh)
    uint64_t m_ulOldestMatchID; // +0x40 guess: name (all ones by default; 64-bit cursor of the match-list loader)
};
static_assert(offsetof(CDAC_DB_Page_Profile, m_ulOldestMatchID) == 0x40, "CDAC_DB_Page_Profile layout");
static_assert(sizeof(CDAC_DB_Page_Profile) == 0x48, "CDAC_DB_Page_Profile size");
