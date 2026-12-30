#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Home@@, .?AVCDAC_UI_Hud@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str ("ShowSocialPanel" @ 0xd16fc0, "Friends" @ 0xd170c0, "Party" @ 0xd16fb8,
//           "ShowSocialFriends" @ 0xd16f30, "ShowSocialParty" @ 0xd170b0,
//           "IsDraggingItem" @ 0xd1f740, "DraggingItemWithDefensiveGem" @ 0xd2d950,
//           "DraggingItemWithOffensiveGem" @ 0xd2d930, "DraggingItemWithSupportGem" @ 0xd2d9c8)
//      imp:tier0.dll!V_stricmp_fast
//      client.dll:0x0ca6a0, 0x0cb080, 0x158230 (3 exact-refs Panorama UI handlers)
// Canonical Panorama UI home-page social tab and HUD item-drag handlers
// (reads panorama_panel2d.h read-only).

#include "networkvar.h"
#include "client_dac_db_page_home.h"
#include "client_player_slot.h"
#include "client_sound_guid.h"
#include "panorama_panel2d.h"
#include "client_ui_root.h"
#include "dac_game_manager.h"
#include "tier1/convar.h"
#include "tier1/utlmap.h"

extern ConVar dac_hud_sandbox_default_player_level; // src: client.dll:0x1148a00 (str "dac_hud_sandbox_default_player_level"); p7

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
}

// src: guess - client.dll:0x182100 sets HasSafeAreaLeft, IsLayoutSmallScreen and hudmode_*.
void UpdateLayoutClasses(CUI_Root* root, panorama::CPanel2D* layoutPanel);

class CDAC_UI_UnderlordStatus; // client_ui_underlord_status.h

struct PlayerSlotLess { // guess: name
    bool operator()(const PlayerSlot_t& a, const PlayerSlot_t& b) const { return a.m_nSlot < b.m_nSlot; }
};

// src: RTTI (.?AVCDAC_UI_Hud@@)
// RTTI bases: CUI_Root at +0x00 (CPanel2D, CGameEventListener at +0x20), IDACGameManager::IChangeHandler at +0x50.
class CDAC_UI_Hud : public CUI_Root, public IDACGameManager::IChangeHandler {
public:
    CDAC_UI_Hud(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x14e700

    void OnGameManagerChanged() override;            // src: client.dll:0x153690 (vtable client.dll:0xd297e0)
    bool OnLayoutChanged(); // src: guess - client.dll:0x1534f0 updates layout classes and camera views
    bool OnSelectPlayerSlot(PlayerSlot_t slot); // src: str "DACSelectPlayerSlot", registered at client.dll:0x14e985
    bool UpdateSelectedPlayerData(); // src: client.dll:0x158cc0, assert text "CDAC_UI_Hud::UpdateSelectedPlayerData"
    bool OnStopDraggingItem(); // src: client.dll:0x158230
    bool OnStopDraggingUnit(); // src: client.dll:0x157f30 (registered by the constructor at 0x14f415)
    bool OnStopDraggingShopUnit(); // src: client.dll:0x158180 (registered by the constructor at 0x14f373)
    bool UpdateSellUnitBar(int nUnitEntIndex); // src: client.dll:0x15d210 (called by 0x159fc0); guess: name
    bool OnSelectedPlayerLeveledUp(); // src: client.dll:0x158860 event "DACSelectedPlayerLeveledUp"
    // src: client.dll:0x1552d0 (called by the sandbox handler client.dll:0x156420): "playerLevel" attribute of the selected
    // child of "PlayerLevelContainer", else the convar default. guess: name; p7
    int GetSandboxPlayerLevel();
    bool OnShowBattlePassProgress(); // src: client.dll:0x1573c0 event "DACShowBattlePassProgress"
    bool OnShowMenuButtons();        // src: client.dll:0x15d040 event "DACShowMenuButtons"
    bool OnToggleMenuButtons(); // src: client.dll:0x15d0b0 (registered by the constructor 0x14e700) // guess: name, str "MenuButtonsVisible"
    // Event handlers registered by the constructor 0x14e700 (guess: names, from the event names)
    bool OnReturnToMainMenu(); // src: client.dll:0x1557d0, str "OnReturnToMainMenu"
    bool OnShowHudZoo(); // src: client.dll:0x15cfc0 event "DACShowHudZoo"
    bool OnHideHudZoo(); // src: client.dll:0x15cfe0 event "DACHideHudZoo"
    bool OnIntroStarted(); // src: client.dll:0x15d000 event "DACIntroStarted"
    bool OnIntroFinished(); // src: client.dll:0x15d020 event "DACIntroFinished"
    bool OnHideMenuButtons(); // src: client.dll:0x15d100 event "DACHideMenuButtons"
    bool OnReturnToDashboard(bool bShowMenuButtons); // src: client.dll:0x15d3d0 event "DACReturnToDashboard"
    bool OnShowHeropediaPopup(); // src: client.dll:0x15e3a0 event "DACShowHeropediaPopup"
    bool OnShowSynergyHighlight(int nSynergy); // src: client.dll:0x15e160 event "DACShowSynergyHighlight"
    bool OnShowLeaderboardTab(); // src: client.dll:0x15d1e0 event "DACShowLeaderboardTab"
    bool OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel); // src: client.dll:0x153600 event "DropDownSelectionChanged"
    bool OnUpdateLocalPlayerTeamMemberData(); // src: client.dll:0x159a40 event "DACUpdateLocalPlayerTeamMemberData"
    bool OnDisplayErrorMessage(const char* pszMessage); // src: client.dll:0x160040 event "DACDisplayErrorMessage"
    bool OnSwitchToDashboard();                      // src: client.dll:0x157de0 str "CDAC_UI_Hud::OnSwitchToDashboard() (hiding hud)\n"
    bool OnSendUnit();                               // src: client.dll:0x15aa10 event "DACSendUnit"
    void SendUnit(int nUnitEntIndex);                // src: client.dll:0x15aa30; guess: name
    bool OnSendShopUnit(int nShopSlot, int nShopGeneration); // src: client.dll:0x15ada0 event "DACSendShopUnit"
    bool OnSendGold(int nGold);                      // src: client.dll:0x15b110 event "DACSendGold"
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    void SendDuosMessage(EDuosMessageType eType, EDuosMessageTargetType eTargetType, int nTarget); // src: client.dll:0x161620; guess: name
    // guess: names. src: linux552 client 0x853b40 and 0x87b2c0, both out of line there and called by the two synergy icon
    // handlers; expanded in client.dll:0x21b7f0 and 0x21bb40.
    bool IsDuosMessageWaitingForTarget() const {
        switch (m_nUnk18c) {
        case k_eDuosMessageType_IWant:
        case k_eDuosMessageType_DoYouWant:
        case k_eDuosMessageType_INoLongerWant:
            return true;
        default:
            return false;
        }
    }
    void SendDuosSynergyMessage(EUnitKeyword eKeyword) {
        SendDuosMessage(static_cast<EDuosMessageType>(m_nUnk18c), k_eDuosMessageTargetType_Synergy, eKeyword);
        m_nUnk18c = k_eDuosMessageType_None;
    }
#endif
    bool OnChatTextSubmitted(); // src: client.dll:0x160f60 event "DACChatTextSubmitted" (0x10a8d1c)
    void SendChatMessage(int nMessageID, bool bTeamOnly); // src: client.dll:0x1601c0 (makes a CMsgClientToServerChatMsg); guess: names
    bool OnToggleFlipBoard(); // src: client.dll:0x160af0 event "DACToggleFlipBoard"
    bool OnEvaluateEndGame(); // src: client.dll:0x15f5a0 event "DACEvaluateEndGame"
    bool OnFinishEndGame(); // src: client.dll:0x15f6d0 event "DACFinishEndGame"
    bool OnStyleClassesChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel); // src: client.dll:0x154da0 event "StyleClassesChanged"
    bool OnSendBoardSpray(uint32_t nBoardSprayID, float flX, float flY); // src: client.dll:0x160820 event "DACSendBoardSpray"; guess: name
    void UpdatePuzzleUI();            // src: client.dll:0x161a80 str "CDAC_UI_Hud::UpdatePuzzleUI"
    bool OnUpdateShopGold(int nGold); // src: client.dll:0x15c350 event "DACUpdateShopGold"
    // guess: name. The text of a chat message: a prepared message by its id, or the player's own text.
    CUtlString GetChatMessageText(PlayerSlot_t playerSlot, uint32_t nMessageID, const char* pszCustomText); // src: client.dll:0x160cc0
    // Sandbox handlers registered by the constructor 0x14e700
    bool OnDebugItemMouseOut(panorama::CPanel2D* pItem); // src: client.dll:0x1561f0 event "DACDebugItemMouseOut"
    bool OnTogglePauseGame(); // src: client.dll:0x15b420 event "DACTogglePauseGame"
    bool OnSettingsChanged(); // src: client.dll:0x153570 event "DACSettingsChanged"
    bool OnDebugCopyShareCode();                     // src: client.dll:0x1554d0 event "DACDebugCopyShareCode"
    bool OnDebugResetTalentsForSelected();           // src: client.dll:0x1558b0 event "DACDebugResetTalentsForSelected"
    // guess: nTeam is 0 for the local player and 1 for the opponent (0x15f170 passes 0)
    bool OnDebugGiveSelected(int nTeam);             // src: client.dll:0x155a90 event "DACDebugGiveSelected"
    bool OnDebugSetAwayTeamBot();                    // src: client.dll:0x156420 event "DACDebugSetAwayTeamBot"
    bool OnDebugSetHomeTeamBot();                    // src: client.dll:0x156560 event "DACDebugSetHomeTeamBot"
    bool OnDebugModifySelectedUnitRank(int nChange); // src: client.dll:0x156750 event "DACDebugModifySelectedUnitRank"
    void FillBotPersonalityList();                   // src: client.dll:0x153710, str "ItemType_BotPersonality"; guess: name
    void FillDebugItemList();                        // src: client.dll:0x1538b0, str "Hero_%d", "ItemType_Hero"; guess: name
    bool PassesDebugSearch(const char* pszName, const CUtlVector<char*>& vecWords); // src: client.dll:0x1568a0; guess: name
    bool OnDebugSearchTextChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel); // src: client.dll:0x156fd0 event "TextEntryChanged"
    void AddDebugBotOption(panorama::CPanel2D* pOption); // src: client.dll:0x1549f0, str "DevBotOption"; guess: name
    bool OnDebugGiveGold(int nGold);                 // src: client.dll:0x156f50 event "DACDebugGiveGold"
    bool OnDebugSetPlayerLevel(int nLevel);          // src: client.dll:0x156f90 event "DACDebugSetPlayerLevel"
    void UpdateDebugTalentOptions();                 // src: client.dll:0x1545c0; guess: name (shows the talents of the selected unit's underlord)
    bool OnSpectateTeammate();                       // src: client.dll:0x15eda0 event "DACSpectateTeammate"
    bool OnSpectatePlayerOpponent();                 // src: client.dll:0x15ebd0 event "DACSpectatePlayerOpponent"
    bool OnPlayerCombatResult(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result); // src: client.dll:0x15cbf0 event "DACPlayerCombatResult"
    bool OnSpectatePlayerAwayGame();                 // src: client.dll:0x15ef30 event "DACSpectatePlayerAwayGame"
    bool ReturnFromSpectating();                     // src: client.dll:0x15eb00; guess: name
    bool SpectatePlayer(PlayerSlot_t slot);          // src: client.dll:0x15e810; guess: name
    void ShowMatchIntro(bool bEnding);                // src: client.dll:0x15c820 (called by 0x15b670); guess: names
    // Game-speed handlers (registered by the constructor 0x14e700; real names unknown). Merged from a private
    // header of the sources (leg2).
    void UpdateTimescaleButtons();     // src: client.dll:0x154bd0, str "decrease_timescale", "HalveTimescaleButton"; guess: name
    bool FUN_00156850();               // src: client.dll:0x156850, str "host_timescale" (reset to 1.0)
    bool FUN_001567f0(float flFactor); // src: client.dll:0x1567f0, str "host_timescale" (scale by a factor)

    // src: child ids of client.dll:0x1513f4..0x151485; the element type is the use in client.dll:0x6caa9f and 0x6cac43
    bool m_bUnk58; // src: guess - initialized to true at 0x14e726
    panorama::CPanel2D* m_pHudModeDropDown;                     // +0x060 guess: name (given to ApplyHudModeSelection, client.dll:0x15366d); cleared at 0x14e758
    panorama::CPanel2D* m_pDebugItemList;                       // +0x068 guess: name (options with the attribute "DropdownType", 0x1545c0)
    uint8_t m_Opaque70[0x08];                                   // +0x070..+0x078 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    panorama::CPanel2D* m_pBotPersonalityList;                  // +0x078 guess: name (filled by 0x153710)
    uint8_t m_Opaque80[0x08];                                   // +0x080..+0x088 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    CUtlVector<char*> m_vecDebugSearchWords;                    // +0x088 guess: name (what the player typed in the search field, 0x156fd0)
    uint8_t m_Opaquea0[0x08];                                   // +0x0a0..+0x0a8 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    panorama::CPanel2D* m_pSelectedDebugItem;                   // +0x0a8 guess: name (attribute "DropdownType", 0x155a90)
    panorama::CPanel2D* m_pSelectedBotPersonality;              // +0x0b0 guess: name (attribute "personalityID", 0x156420)
    uint8_t m_Opaqueb8[0x08];                                   // +0x0b8..+0x0c0 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    panorama::CPanel2D* m_pPlayerStateContainer;                // +0x0c0 child id "PlayerStateContainer" (client.dll:0x15139f); its handler does nothing without it (client.dll:0x159a4f). guess: type
    uint8_t m_Opaquec8[0x08];                                   // +0x0c8..+0x0d0 // RULE-EXCEPTION: filler-member, the child "SelectedUnitContainer" (client.dll:0x1513c6)
    panorama::CPanel2D* m_pSellUnitBar;                         // +0x0d0 child id "SellUnitBar" (client.dll:0x151a82)
    uint8_t m_Opaqued8[0x10];                                   // +0x0d8..+0x0e8 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    class CDAC_UI_SendUnitBar* m_pSendUnitBar;                  // +0x0e8 guess: name (CanSendUnit is called on it, client.dll:0x15aacf)
    uint8_t m_Opaquef0[0x20];                                   // +0x0f0..+0x110 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    panorama::CPanel2D* m_pShopGold;                            // +0x110 guess: name (the gold fountain starts here, client.dll:0x15c471)
    panorama::CPanel2D* m_pErrorMessage;                        // +0x118 guess: name (shows the dialog variable "error_message")
    int m_nErrorMessageTime;                                    // +0x120 guess: name (the time it was shown, sent with "DACDismissErrorMessage")
    uint8_t m_Opaque124[0x1c];                                  // +0x124..+0x140 // RULE-EXCEPTION: filler-member, child panels that are not declared yet
    CDAC_UI_UnderlordStatus* m_pPlayerProfile;                  // +0x140 child id "PlayerProfile"
    class CDAC_UI_HudPlayerIcons* m_pPlayerIcons;               // +0x148 child id "PlayerIcons" (its method 0x162ff0 is called at 0x158f39)
    CDAC_UI_UnderlordStatus* m_pOpponentPlayerProfile;          // +0x150 child id "OpponentPlayerProfile"
    // src: child names in InitHud (0x15147e, 0x1519cc, 0x151bd2, 0x151c03).
    // Unknown field widths from constructor stores at 0x14e844..0x14e885.
    CDAC_UI_UnderlordStatus* m_pDuosBuddyPlayerProfile; // +0x158
    void* m_pUnk160;
    panorama::CPanel2D* m_pMatchIntro;             // +0x168
    bool m_bUnk170;
    panorama::CPanel2D* m_pChat;                   // +0x178
    panorama::CTextEntry* m_pDebugSearchFilterTextEntry; // +0x180
    bool m_bUnk188;
    int m_nUnk18c; // the EDuosMessageType the player answers, 0 without one (client.dll:0x15b1da, 0x15b3bd)
    uint16_t m_nUnk190;
    bool m_bUnk192;
    int m_nUnk194;
    int m_nSelectedPlayerGold; // src: guess - client.dll:0x15a595 caches CMsgPublicPlayerState::gold()
    uint8_t m_Opaque19c[0x18]; // +0x19c..+0x1b4 // RULE-EXCEPTION: filler-member, members that are not declared yet
    CWorldMapSoundGuid m_hIntroSound; // +0x1b4 guess: name; the sound that fades out when the match outro starts (client.dll:0x185d10)
    uint32_t m_nUnk1b8;        // +0x1b8
    CWorldMapSoundGuid m_hDragSound; // +0x1bc guess: name; "DAC_UI.Arena_HoldUnit_lp" while a unit is dragged (client.dll:0x157eb0, 0x1580c0)
    bool m_bUnk1c0;            // +0x1c0
    bool m_bPlayedEndGameMusic; // +0x1c1 guess: name (client.dll:0x15f678)
    uint8_t m_Opaque1c2[0x1e]; // +0x1c2..+0x1e0 // RULE-EXCEPTION: filler-member, members that are not declared yet
    CUtlVector<panorama::CPanel2D*> m_vecBenchSlots; // +0x1e0 guess: name (classes "BenchSlotDragSourceHovered", "BenchSlotDragDestinationHovered")
    CUtlMap<PlayerSlot_t, bool, int, PlayerSlotLess> m_mapMutedPlayers; // +0x1f8 guess: name; a set value hides the player's chat (0x160cd3)
    bool m_bUnk228;
    bool m_bUnk229; // +0x229 the end of the game is not evaluated while it is set, OnFinishEndGame clears it (client.dll:0x15f5a6, 0x15f79b)
    bool m_bUnk22a; // +0x22a the end of the game is not evaluated while it is set (client.dll:0x15f5b6)
    bool m_bFinishedEndGame; // +0x22b guess: name (client.dll:0x15f6e6)
    uint8_t m_Opaque22c[0x0c]; // +0x22c..+0x238 // RULE-EXCEPTION: filler-member, members that are not declared yet
    // src: guess - CountdownTimer duration and timestamp written by SpectatePlayer (client.dll:0x15e8cc).
    CNetworkVariableBase<float> m_flSpectateTransitionDuration;
    CNetworkVariableBase<float> m_flSpectateTransitionEndTime;
    uint8_t m_Opaque240[0x20]; // +0x240..+0x260 // RULE-EXCEPTION: filler-member, members that are not declared yet
};
static_assert(offsetof(CDAC_UI_Hud, m_flSpectateTransitionDuration) == 0x238, "HUD spectate duration");
static_assert(sizeof(CDAC_UI_Hud) == 0x260, "CDAC_UI_Hud size"); // allocation size in the factory client.dll:0x14a770
static_assert(offsetof(CDAC_UI_Hud, m_vecDebugSearchWords) == 0x88, "CDAC_UI_Hud::m_vecDebugSearchWords");
static_assert(offsetof(CDAC_UI_Hud, m_vecBenchSlots) == 0x1e0, "CDAC_UI_Hud::m_vecBenchSlots");
static_assert(offsetof(CDAC_UI_Hud, m_mapMutedPlayers) == 0x1f8, "CDAC_UI_Hud::m_mapMutedPlayers");
static_assert(offsetof(CDAC_UI_Hud, m_pBotPersonalityList) == 0x78, "CDAC_UI_Hud::m_pBotPersonalityList");
static_assert(offsetof(CDAC_UI_Hud, m_nSelectedPlayerGold) == 0x198, "CDAC_UI_Hud::m_nSelectedPlayerGold");
static_assert(offsetof(CDAC_UI_Hud, m_pSelectedBotPersonality) == 0xb0, "CDAC_UI_Hud::m_pSelectedBotPersonality");
static_assert(offsetof(CDAC_UI_Hud, m_pPlayerStateContainer) == 0xc0, "CDAC_UI_Hud::m_pPlayerStateContainer");
static_assert(offsetof(CDAC_UI_Hud, m_pSendUnitBar) == 0xe8, "CDAC_UI_Hud::m_pSendUnitBar");
static_assert(offsetof(CDAC_UI_Hud, m_pErrorMessage) == 0x118, "CDAC_UI_Hud::m_pErrorMessage");
static_assert(offsetof(CDAC_UI_Hud, m_pPlayerProfile) == 0x140, "CDAC_UI_Hud::m_pPlayerProfile");
static_assert(offsetof(CDAC_UI_Hud, m_pOpponentPlayerProfile) == 0x150, "CDAC_UI_Hud::m_pOpponentPlayerProfile");

extern CDAC_UI_Hud* g_pDACUIHud; // src: client.dll:0x1131c08 (stored by the constructor 0x14e953); guess: name
static_assert(offsetof(CDAC_UI_Hud, m_pHudModeDropDown) == 0x60, "CDAC_UI_Hud::m_pHudModeDropDown");
