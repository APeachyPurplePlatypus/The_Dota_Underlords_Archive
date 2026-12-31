#pragma once
// Layouts of client.dll game UI panel classes whose factory (new Class(parent client panel, id)) calls an out-of-line
// constructor. Class names: RTTI of the vtable the constructor stores. Sizes: the operator new argument of the factory.
// Members: the stores of the constructor; child pointers are named after the layout id whose lookup result they receive.
// Members called m_<type>Field<offset> are known by offset, width and constructor value only.
// CDAC_DB_Page_Home, CDAC_DB_Page_Play, CDAC_DB_Page_Heropedia, CDAC_UI_LeaderboardEntry and CDAC_UI_NonoGram_Puzzle also have
// partial declarations in older handler headers; those headers cannot be used in one translation unit with this one.
#include <stddef.h>
#include <stdint.h>
#include "client_dac_ui_underlord_scene_panel.h" // CDAC_UI_ScenePanel
#include "client_ui_canvas.h" // panorama::CRenderPanel
#include "client_dac_db_page_home.h"
#include "client_ui_page.h"
#include "client_notification_subtype.h"
#include "client_player_slot.h"
#include "panorama_panel2d.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class CDAC_UI_ParticleScenePanel;
class item_definition_index_t;             // econ_item_definition_index.h
enum EDuosMessageType : int32_t;           // client_panorama_uievent_factories.h
enum EDuosMessageTargetType : int32_t;     // client_panorama_uievent_factories.h

// src: RTTI .?AVCDAC_UI_Poster_BattlePass_Level@@ (vtable client.dll:0xd3f4e0), constructor 0x1d39e0, factory 0x1d3950 (0x30 bytes);
//      str "file://{resources}/layout/dac_ui_poster_battlepass_level.xml"
class CDAC_UI_Poster_BattlePass_Level : public panorama::CPanel2D {
public:
    CDAC_UI_Poster_BattlePass_Level(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1d39e0

    panorama::CPanel2D* m_pLevelRandomized; // +0x20 child "BPLevelRandomized"
    int32_t m_nLevel; // +0x28 guess: name (constructor -1, then 0)
};
static_assert(offsetof(CDAC_UI_Poster_BattlePass_Level, m_nLevel) == 0x28, "CDAC_UI_Poster_BattlePass_Level::m_nLevel");
static_assert(sizeof(CDAC_UI_Poster_BattlePass_Level) == 0x30, "CDAC_UI_Poster_BattlePass_Level size");

// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (vtable client.dll:0xd13070), constructor 0xe2280, factory 0xe1e60 (0x38 bytes);
//      str "file://{resources}/layout/dac_db_page_underlords.xml"
class CDAC_DB_Page_Underlords : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Underlords(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xe2280
    bool OnResolutionChanged();     // src: client.dll:0xe2970 event "DACResolutionChanged"
    bool OnHorizontalStep(int direction); // src: client.dll:0xe2e00 event "DACUnderlordsViewChange"
    void SelectCurrentUnderlord();  // src: client.dll:0xe2ce0; guess: name (called when the page is shown)

    panorama::CPanel2D* m_pUnderlordsBody; // +0x28 child "UnderlordsBody"
    int32_t m_nCurrentUnderlord; // +0x30 guess: name (constructor 0)
};
static_assert(offsetof(CDAC_DB_Page_Underlords, m_nCurrentUnderlord) == 0x30, "CDAC_DB_Page_Underlords::m_nCurrentUnderlord");
static_assert(sizeof(CDAC_DB_Page_Underlords) == 0x38, "CDAC_DB_Page_Underlords size");

// src: RTTI .?AVCDAC_UI_Turbo_Shop@@ (vtable client.dll:0xd54320), constructor 0x227720, factory 0x227200 (0x40 bytes);
//      str "file://{resources}/layout/dac_ui_turbo_shop.xml"
class CDAC_UI_Turbo_Shop : public panorama::CPanel2D {
public:
    CDAC_UI_Turbo_Shop(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x227720
    ~CDAC_UI_Turbo_Shop() override; // src: client.dll:0x227b00 (73 B, scalar deleting destructor)

    static CDAC_UI_Turbo_Shop* s_pInstance; // src: client.dll:0x1181858; guess: name (cleared by the destructor)

    int32_t m_nPlayerSlot; // +0x20 guess: name (constructor -1)
    bool m_bVisible; // +0x24 guess: name (constructor false)
    panorama::CPanel2D* m_pOfferings[3]; // +0x28 children "offering_%d", created by the constructor in a loop of three
};
static_assert(offsetof(CDAC_UI_Turbo_Shop, m_pOfferings) == 0x28, "CDAC_UI_Turbo_Shop::m_pOfferings");
static_assert(sizeof(CDAC_UI_Turbo_Shop) == 0x40, "CDAC_UI_Turbo_Shop size");

// src: RTTI .?AVCDAC_DB_Page_Play@@ (vtable client.dll:0xd141e8), constructor 0xd24b0, factory 0xcfb50 (0x40 bytes);
//      str "file://{resources}/layout/dac_db_page_play.xml"
class CDAC_DB_Page_Play : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Play(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xd24b0

    bool m_bNeedsRefresh; // +0x28 guess: name (constructor true)
    int32_t m_nField2C; // +0x2c guess: +0x2c..+0x3c are zeroed with two 64-bit stores
    int32_t m_nField30; // +0x30
    int32_t m_nField34; // +0x34
    int32_t m_nField38; // +0x38
    bool m_bField3C; // +0x3c guess: two flags zeroed with one 16-bit store
    bool m_bField3D; // +0x3d
};
static_assert(offsetof(CDAC_DB_Page_Play, m_bField3D) == 0x3d, "CDAC_DB_Page_Play::m_bField3D");
static_assert(sizeof(CDAC_DB_Page_Play) == 0x40, "CDAC_DB_Page_Play size");

// src: RTTI .?AVCDAC_UI_LeaderboardEntry@@ (vtable client.dll:0xd27f48), constructor 0x1763d0, factory 0x176340 (0x48 bytes);
//      str "file://{resources}/layout/dac_ui_leaderboard_entry.xml"
struct DACMatchStateChange_t; // client_dac_match_state.h

class CDAC_UI_LeaderboardEntry : public panorama::CPanel2D {
public:
    CDAC_UI_LeaderboardEntry(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1763d0

    bool OnMuteClicked();                                       // src: client.dll:0x1769b0 event "DACLeaderboardEntryMuteClicked"
    bool OnMatchStateChanged(const DACMatchStateChange_t& change); // src: client.dll:0x177b00 event "DACMatchStateChanged"
    // guess: names from the events
    bool OnPlayerCombatResult(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result); // src: client.dll:0x177e60
    bool OnShowHealthDelta(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result,
                           bool bAnimate); // src: client.dll:0x177cc0 event "DACShowLeaderboardHealthDelta"
    bool OnPlayerLevelUp(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nLevel); // src: client.dll:0x177fd0 event "DACPlayerLevelUp"
    bool OnShowGoldDelta(PlayerSlot_t playerSlot); // src: client.dll:0x177c10 event "DACShowLeaderboardGoldDelta"
    bool OnHideDeltas(PlayerSlot_t playerSlot);    // src: client.dll:0x177c50 event "DACHideLeaderboardDeltas"

    bool m_bLocalPlayer; // +0x20 guess: name (constructor false)
    int32_t m_nRank; // +0x24 guess: name (constructor -1)
    int32_t m_nGoldDelta; // +0x28 str "leaderboard_gold_delta" (client.dll:0x177e60)
    bool m_bShowNotifications; // +0x2c client_dac_ui_leaderboard_entry.h (constructor true)
    PlayerSlot_t m_nEventPlayerSlot; // +0x2d guess: name (the slot given to the mute and delta events; constructor 0)
    panorama::CPanel2D* m_pEventNotificationContainer; // +0x30 child "EventNotificationContainer"
    CDAC_UI_ParticleScenePanel* m_pParticleBG; // +0x38 child "ParticleBG"
    bool m_bField40; // +0x40 constructor false
};
static_assert(offsetof(CDAC_UI_LeaderboardEntry, m_bField40) == 0x40, "CDAC_UI_LeaderboardEntry::m_bField40");
static_assert(sizeof(CDAC_UI_LeaderboardEntry) == 0x48, "CDAC_UI_LeaderboardEntry size");

// src: RTTI .?AVCDAC_DB_Page_Heropedia@@ (vtable client.dll:0xd0cea0), constructor 0xb6680, factory 0xb65f0 (0x60 bytes);
//      str "file://{resources}/layout/dac_db_page_heropedia.xml"
class CDAC_DB_Page_Heropedia : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb6680

    panorama::CPanel2D* m_pHowToPlayTab; // +0x28 child "HowToPlayTabContainer"
    panorama::CPanel2D* m_pSeasonTab; // +0x30 child "SeasonTabContainer"
    panorama::CPanel2D* m_pHeroesTab; // +0x38 child "HeroesTabContainer"
    panorama::CPanel2D* m_pUnderlordsTab; // +0x40 child "UnderlordsTabContainer"
    panorama::CPanel2D* m_pItemsTab; // +0x48 child "ItemsTabContainer"
    panorama::CPanel2D* m_pSynergiesTab; // +0x50 child "SynergiesTabContainer"
    panorama::CPanel2D* m_pCreepsTab; // +0x58 child "CreepsTabContainer"
};
static_assert(offsetof(CDAC_DB_Page_Heropedia, m_pCreepsTab) == 0x58, "CDAC_DB_Page_Heropedia::m_pCreepsTab");
static_assert(sizeof(CDAC_DB_Page_Heropedia) == 0x60, "CDAC_DB_Page_Heropedia size");

// src: RTTI .?AVCDAC_UI_MiniProfile@@ (vtable client.dll:0xd271b0), constructor 0x186d50, factory 0x186960 (0x68 bytes);
//      str "file://{resources}/layout/dac_ui_miniprofile.xml"
class CDAC_UI_PlayerAvatar;
class CDAC_UI_MiniProfile : public panorama::CPanel2D {
public:
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x1873b0
    CDAC_UI_MiniProfile(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x186d50

    bool OnUpdateSelectedPlayerData(); // src: str "DACUpdateSelectedPlayerData", bound at client.dll:0x186efb
    void UpdatePlayerState(const class CMsgPublicPlayerState& state); // src: guess - 0x187880 sets playerStateHP, level and EXP

    panorama::CPanel2D* m_pEXPGraph; // +0x20 child "PlayerEXPGraph"
    int32_t m_nAccountID; // +0x28 filled by the constructor from a call result
    bool m_bField2C; // +0x2c constructor false
    int32_t m_nPlayerSlot; // +0x30 guess: name (constructor -1)
    bool m_bField34; // +0x34 constructor true
    CDAC_UI_PlayerAvatar* m_pProfileAvatar; // +0x38 child "PlayerProfileAvatar"
    panorama::CPanel2D* m_pEXPContainer; // +0x40 child "PlayerEXPContainer"
    panorama::CPanel2D* m_pBPLevelBadge; // +0x48 child "BPLevelBadgePanel"
    panorama::CPanel2D* m_pPrestigeLevelBadge; // +0x50 child "PrestigeLevelBadgePanel"
    int32_t m_nField58; // +0x58 constructor zero
    bool m_bShowParticles; // +0x5c str "showparticles"
    bool m_bShowName; // +0x5d str "showname"
    bool m_bAllowActions; // +0x5e str "allowactions"
    bool m_bField5F; // +0x5f constructor false (part of 8-byte clear at +0x58)
    bool m_bSelectedPlayer; // +0x60 constructor false
};
static_assert(offsetof(CDAC_UI_MiniProfile, m_bSelectedPlayer) == 0x60, "CDAC_UI_MiniProfile::m_bSelectedPlayer");
static_assert(sizeof(CDAC_UI_MiniProfile) == 0x68, "CDAC_UI_MiniProfile size");

// src: RTTI .?AVCDAC_UI_NonoGram_Puzzle@@ (vtable client.dll:0xd36ac0), constructor 0x197240, factory 0x1971b0 (0x60 bytes);
//      str "file://{resources}/layout/dac_ui_nonogram_puzzle.xml"
class CDAC_UI_NonoGram_Puzzle : public panorama::CPanel2D {
public:
    CDAC_UI_NonoGram_Puzzle(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x197240

    panorama::CPanel2D* m_pPuzzleContainer; // +0x20 child "PuzzleContainer"
    panorama::CPanel2D* m_pRowHeaders; // +0x28 child "RowHeaders"
    panorama::CPanel2D* m_pColumnHeaders; // +0x30 child "ColumnHeaders"
    panorama::CPanel2D* m_pSolvedPicture; // +0x38 child "SolvedPicture"
    CUtlString m_strField40; // +0x40 CUtlString::Set 0xbf7c40 in the constructor
    CUtlString m_strField48; // +0x48 the same
    int32_t m_nLastRow; // +0x50 guess: name; +0x50 and +0x54 are set to -1 with one 64-bit store
    int32_t m_nLastColumn; // +0x54 guess: name
    uint16_t m_nChallengeID; // +0x58 client_dac_ui_nonogram_puzzle.h
};
static_assert(offsetof(CDAC_UI_NonoGram_Puzzle, m_nChallengeID) == 0x58, "CDAC_UI_NonoGram_Puzzle::m_nChallengeID");
static_assert(sizeof(CDAC_UI_NonoGram_Puzzle) == 0x60, "CDAC_UI_NonoGram_Puzzle size");

// guess: names. What the container last showed for one notification. src: client.dll:0x1b74c0 (copy), 0x19e63a (new entry), 0x19e715 (time)
struct ShownNotification_t {
    CUtlVector<SNotificationSubtype> m_vecSubtypes; // +0x00
    double m_flTime;                                // +0x18 Plat_FloatTime
    bool m_bUnk20;                                  // +0x20 not read yet
};
static_assert(sizeof(ShownNotification_t) == 0x28, "ShownNotification_t size");

// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (vtable client.dll:0xd365b0), constructor 0x1992e0, factory 0x199250 (0xb0 bytes);
//      str "file://{resources}/layout/dac_ui_notification_container.xml"
class CDAC_UI_NotificationContainer : public panorama::CPanel2D {
public:
    CDAC_UI_NotificationContainer(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1992e0

    virtual ~CDAC_UI_NotificationContainer() override; // src: client.dll:0x199830

    // Handlers registered by the constructor. guess: names from the events, parameter names from the dialog variables.
    bool OnTeammateDuosMessage(uint32_t nSender, EDuosMessageType eMessage, EDuosMessageTargetType eTarget, uint32_t nTarget); // src: client.dll:0x199bd0
    bool OnPlayerCombinedHero(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nUnk3, uint32_t nUnk4, uint32_t nUnk5,
                              bool bUnk6); // src: client.dll:0x19b770 event "DACPlayerCombinedHero"
    bool OnPlayerSelectedTalent(uint32_t nNotificationID, PlayerSlot_t playerSlot, item_definition_index_t nTalent); // src: client.dll:0x19c860
    bool OnNotificationChanged(uint32_t nNotificationID, const CUtlVector<SNotificationSubtype>& vecSubtypes); // src: client.dll:0x19e520
    bool OnDebugShowNotification(uint32_t nUnk1); // src: client.dll:0x19cb30 event "DACDebugShowNotification"; guess: parameter type
    bool OnPlayerEliminated(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nFinalPosition, PlayerSlot_t eliminatorSlot,
                            bool bKnockout); // src: client.dll:0x19c0d0 event "DACPlayerEliminated"
    bool OnItemChangedOwner(uint32_t nNotificationID, PlayerSlot_t oldPlayerSlot, PlayerSlot_t newPlayerSlot,
                            int nItemID); // src: client.dll:0x19c210 event "DACItemChangedOwner"
    bool OnPlayerLevelUp(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nLevel); // src: client.dll:0x19c410 event "DACPlayerLevelUp"
    bool OnPlayerAcquiredItem(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nItemID); // src: client.dll:0x19c5c0 event "DACPlayerAcquiredItem"
    bool OnPlayerChatMessage(const class CMsgServerToClientChatMsg& message); // src: client.dll:0x1999b0 event "DACPlayerChatMessage"
    bool OnPlayerCombatResult(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result); // src: client.dll:0x19bc00
    bool OnAsyncUpdate(); // src: client.dll:0x19a090 event "AsyncUpdate"
    bool OnNotificationUpVoted(uint32_t nNotificationID); // src: client.dll:0x19e0c0 event "DACNotificationUpVoted"

    // guess: name. Makes the notification from a layout snippet, or returns null.
    panorama::CPanel2D* CreateNotification(const char* pszSnippet, uint32_t nNotificationID, bool bEvent); // src: client.dll:0x19a200
    bool ShowsLocalPlayer() const; // src: client.dll:0x199760; guess: name
    void HideNotification(panorama::CPanel2D* pNotification); // src: client.dll:0x199f50 (class "Hiding"); guess: name
    void UpdateNotifications(); // src: client.dll:0x19ace0; guess: name

    // guess: name. Whether the container shows the notifications of a player.
    // src: the same expansion in client.dll:0x19c410 (at 0x19c4fc), 0x19c5c0 (at 0x19c695) and 0x199760
    bool ShowsPlayer(PlayerSlot_t playerSlot) const { return m_vecPlayerSlots.Find(playerSlot) != -1; }

    int32_t m_nPlayerSlot; // +0x20 guess: name (constructor -1)
    bool m_bField24; // +0x24 constructor true
    CUtlVector<PlayerSlot_t> m_vecPlayerSlots; // +0x28 guess: name (the players whose notifications the container shows)
    PlayerSlot_t m_nEventPlayerSlot; // +0x40 guess: name (constructor 0)
    panorama::CPanel2D* m_pEventNotificationContainer; // +0x48 child "EventNotificationContainer"
    CUtlVector<panorama::CPanel2D*> m_vecPending; // +0x50 guess: name and element type
    CUtlVector<panorama::CPanel2D*> m_vecEvents; // +0x68 guess: name and element type
    CUtlMap<int32_t, ShownNotification_t, unsigned short> m_mapShownNotifications; // +0x80 guess: name; by notification id
    bool m_bFieldA8; // +0xa8 constructor false
    int32_t m_nDebugWinStreak; // +0xac guess: name (constructor -1; a positive value replaces the player's win streak once)
};
static_assert(offsetof(CDAC_UI_NotificationContainer, m_nDebugWinStreak) == 0xac, "CDAC_UI_NotificationContainer::m_nDebugWinStreak");
static_assert(sizeof(CDAC_UI_NotificationContainer) == 0xb0, "CDAC_UI_NotificationContainer size");

class CDAC_UI_DPSChart;  // client_ui_dps_chart.h
class CDAC_UI_Inventory; // client_ui_inventory.h

// src: RTTI .?AVCDAC_UI_HudPlayerIcons@@ (vtable client.dll:0xd29398), constructor 0x162bc0, factory 0x162b30 (0xa8 bytes);
//      str "file://{resources}/layout/dac_ui_hud_player_icons.xml"
class CDAC_UI_HudPlayerIcons : public panorama::CPanel2D {
public:
    CDAC_UI_HudPlayerIcons(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x162bc0

    // Handlers registered by the constructor for the events of the same names
    bool OnShowItemsTab();       // src: client.dll:0x163e00 event "DACShowItemsTab"
    bool OnShowSynergiesTab();   // src: client.dll:0x163ed0 event "DACShowSynergiesTab"
    bool OnShowBattleStatsTab(); // src: client.dll:0x163f80 event "DACShowBattleStatsTab"
    bool OnEnableBattleStats();  // src: client.dll:0x163da0 event "DACEnableBattleStats"
    bool OnResolutionChanged();  // src: client.dll:0x164030 events "DACResolutionChanged" and "DACForceMobileLayoutChanged"
    bool OnLoadPuzzleCode(int32_t nPuzzleCode); // src: client.dll:0x1642a0 event "DACLoadPuzzleCode" (RTTI CUIEvent1<int>)

    int32_t m_nRightPlayer; // +0x20 guess: name (constructor -1, then the "RightPlayer" attribute)
    int32_t m_nField24; // +0x24 +0x24 and +0x28 are zeroed with one 64-bit store
    int32_t m_nField28; // +0x28
    panorama::CPanel2D* m_pSynergiesSection; // +0x30 child "SynergiesSection"
    panorama::CPanel2D* m_pSynergyIcons; // +0x38 child "SynergyIcons"
    int32_t m_nField40; // +0x40 constructor 0
    panorama::CPanel2D* m_pItemsSection; // +0x48 child "ItemsSection"
    CDAC_UI_Inventory* m_pItems; // +0x50 child "Items" (client.dll:0x167f40 is called on it)
    panorama::CPanel2D* m_pBattleStatsSection; // +0x58 child "BattleStatsSection"
    panorama::CPanel2D* m_pBattleStats; // +0x60 child "BattleStats"
    CDAC_UI_DPSChart* m_pDPS; // +0x68 child "DPS"
    panorama::CPanel2D* m_pField70; // +0x70 guess: type (constructor null)
    float m_flAspectNarrow; // +0x78 guess: name (constructor 4/3)
    float m_flAspectWide; // +0x7c guess: name (constructor 16/9)
    uint64_t m_ulField80; // +0x80 guess: types; +0x80..+0xa0 are zeroed with four 64-bit stores
    uint64_t m_ulField88; // +0x88
    uint64_t m_ulField90; // +0x90
    uint64_t m_ulField98; // +0x98
    bool m_bFieldA0; // +0xa0 constructor false
    bool m_bFieldA1; // +0xa1
    bool m_bFieldA2; // +0xa2
};
static_assert(offsetof(CDAC_UI_HudPlayerIcons, m_bFieldA2) == 0xa2, "CDAC_UI_HudPlayerIcons::m_bFieldA2");
static_assert(sizeof(CDAC_UI_HudPlayerIcons) == 0xa8, "CDAC_UI_HudPlayerIcons size");

// src: RTTI .?AVCDAC_DB_Page_Zoo@@ (vtable client.dll:0xd12d80), constructor 0xe3610, factory 0xe3220 (0x80 bytes);
//      str "file://{resources}/layout/dac_db_page_zoo.xml"
class CDAC_DB_Page_Zoo : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Zoo(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xe3610

    panorama::CPanel2D* m_pGameModeDropDown; // +0x28 child "GameModeDropDown" (looked up by 0xe3cc0, like the next nine)
    panorama::CPanel2D* m_pPositionDropDown; // +0x30 child "PositionDropDown"
    panorama::CPanel2D* m_pRankedCheckbox; // +0x38 child "RankedCheckbox"
    panorama::CPanel2D* m_pCompleteChallengesCheckbox; // +0x40 child "CompleteChallengesCheckbox"
    panorama::CPanel2D* m_pInitialCurrency; // +0x48 child "InitialCurrencyTextEntry"
    panorama::CPanel2D* m_pAddCurrency; // +0x50 child "AddCurrencyTextEntry"
    panorama::CPanel2D* m_pInitialRank; // +0x58 child "InitialRankTextEntry"
    panorama::CPanel2D* m_pFinalRank; // +0x60 child "FinalRankTextEntry"
    panorama::CPanel2D* m_pInitialDuosRank; // +0x68 child "InitialDuosRankTextEntry"
    panorama::CPanel2D* m_pFinalDuosRank; // +0x70 child "FinalDuosRankTextEntry"
    int32_t m_nGameMode; // +0x78 guess: name (written by 0xe3cc0 +0x2dc; constructor 1)
    int32_t m_nPosition; // +0x7c guess: name (constructor 1)
};
static_assert(offsetof(CDAC_DB_Page_Zoo, m_nPosition) == 0x7c, "CDAC_DB_Page_Zoo::m_nPosition");
static_assert(sizeof(CDAC_DB_Page_Zoo) == 0x80, "CDAC_DB_Page_Zoo size");

// guess: names. One courier of the weekly race.
// src: client.dll:0x2406d0 (0x48-byte steps, odds and places), 0x240af0..0x240b36 (panel, times)
struct CourierRacer_t {
    uint64_t m_ulField0;             // +0x00 not read yet
    int32_t m_nOdds;                 // +0x08 a win pays the bet and this many times the bet
    CUtlVector<float> m_vecTimes;    // +0x10 when the racer passes each marker
    CUtlVector<int32_t> m_vecPlaces; // +0x28 the place at each marker, the last one is the finish
    panorama::CPanel2D* m_pPanel;    // +0x40
};
static_assert(sizeof(CourierRacer_t) == 0x48, "CourierRacer_t size");

// src: RTTI .?AVCDAC_UI_Weekly_Challenge@@ (vtable client.dll:0xd521b0), constructor 0x23dca0, factory 0x23dc10 (0x78 bytes);
//      str "file://{resources}/layout/dac_ui_weekly_challenge.xml"
class CDAC_UI_Weekly_Challenge : public panorama::CPanel2D {
public:
    CDAC_UI_Weekly_Challenge(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x23dca0
    bool OnPlaceCourierBet(int nCourier); // src: client.dll:0x240490 event "DACPlaceCourierBet"
    bool OnFinishCourierRace();           // src: client.dll:0x2406d0 event "DACFinishCourierRace"

    panorama::CPanel2D* m_pPuzzleHistogram; // +0x20 child "PuzzleHistogram"
    panorama::CPanel2D* m_pTimeRemainingLabel; // +0x28 child "TimeRemainingLabel"
    panorama::CPanel2D* m_pNonoGramPuzzle; // +0x30 child "NonoGramPuzzle"
    bool m_bField38; // +0x38 two flags zeroed with one 16-bit store
    bool m_bField39; // +0x39
    int32_t m_nField3C; // +0x3c guess: types; +0x3c..+0x4c (with the racer count) are zeroed with two 64-bit stores
    int32_t m_nField40; // +0x40
    int32_t m_nField44; // +0x44
    CUtlVector<CourierRacer_t> m_vecRacers; // +0x48 guess: name
    CUtlVector<int32_t> m_vecBets; // +0x60 guess: name (the gold on each racer, client.dll:0x24052b)
};
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_vecBets) == 0x60, "CDAC_UI_Weekly_Challenge::m_vecBets");
static_assert(sizeof(CDAC_UI_Weekly_Challenge) == 0x78, "CDAC_UI_Weekly_Challenge size");

// src: RTTI .?AVCDAC_UI_ParticleProgressBar@@ (vtable client.dll:0xd36330), constructor 0x1a1d50, factory 0x1a1cc0 (0x50 bytes)
class CDAC_UI_ParticleProgressBar : public panorama::CPanel2D {
public:
    CDAC_UI_ParticleProgressBar(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1a1d50
    void OnLayoutTraverse(float flWidth, float flHeight) override; // src: client.dll:0x1a2160, slot 7
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0x1a2340, slot 26
    void UpdateParticles(); // src: guess - refresh particle panels after layout, client.dll:0x1a26e0

    float m_flMin; // +0x20 guess: name (constructor 0)
    float m_flMax; // +0x24 guess: name (constructor 1.0f)
    float m_flValue; // +0x28 guess: name (constructor 0)
    bool m_bField2D; // +0x2d two flags zeroed with one 16-bit store; +0x2c is not written by the constructor
    bool m_bField2E; // +0x2e
    panorama::CPanel2D* m_pLeft; // +0x30 child "%s_Left" (style "ProgressBarLeft")
    panorama::CPanel2D* m_pRight; // +0x38 child "%s_Right" (style "ProgressBarRight")
    CDAC_UI_ParticleScenePanel* m_pLeftParticle; // +0x40 child "%s_LeftParticle"
    CDAC_UI_ParticleScenePanel* m_pLeftParticleComplete; // +0x48 child "%s_LeftParticleComplete"
};
static_assert(offsetof(CDAC_UI_ParticleProgressBar, m_pLeftParticleComplete) == 0x48, "CDAC_UI_ParticleProgressBar::m_pLeftParticleComplete");
static_assert(sizeof(CDAC_UI_ParticleProgressBar) == 0x50, "CDAC_UI_ParticleProgressBar size");
