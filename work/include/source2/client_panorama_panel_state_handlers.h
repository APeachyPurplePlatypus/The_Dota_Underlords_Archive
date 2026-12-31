#pragma once
// src: RTTI (.?AVCDAC_UI_ItemSelect@@, .?AVCDAC_UI_Popup_Hero@@, .?AVCDAC_UI_UnderlordConfig@@,
//            .?AVCPanel2D@panorama@@ in client.dll)
//      str ("MinimumPage" @ 0xd19640, "MaximumPage" @ 0xd19630, "AnimateIn" @ 0xd47828,
//           "AnimateOut" @ 0xd477f8, "IsBotMatch" @ 0xd119a0, "Hidden" @ 0xd111c8,
//           "HideGameStatePanel" @ 0xd2e580, "CollapseItemChoices" @ 0xd2fa28,
//           "ShowAbility" @ 0xd3d7d0, "ShowStats" @ 0xd3d8b0, "UnderlordIsSelected" @ 0xd549c8)
//      client.dll:0x0dc130, 0x0ec620, 0x160190, 0x16e5c0, 0x1bd8a0, 0x1bd8f0, 0x1e7a20, 0x22a380
// Canonical Panorama UI panel CSS-class state handlers (reads panorama_panel2d.h read-only).

#include "panorama_panel2d.h"
#include "client_ui_popup.h"
#include "client_panorama_uievent_factories_ext.h" // UnderlordID_t

struct CDACBotMatchFilterFunctor {
    void* m_pOwner;
    bool m_bHideBotMatches;

    bool operator()(panorama::CPanel2D* const& pPanelRef) const; // src: client.dll:0x0ec620
};
static_assert(offsetof(CDACBotMatchFilterFunctor, m_bHideBotMatches) == 0x08, "CDACBotMatchFilterFunctor::m_bHideBotMatches");

class CDACPanelStateEventHandler : public panorama::CPanel2D {
public:
    bool OnSetPageBounds(bool bAtMin, bool bAtMax); // src: client.dll:0x0dc130
    bool OnShowGameStatePanel(bool bShow);          // src: client.dll:0x160190
    bool OnAnimateOut();                            // src: client.dll:0x1e7a20
};

// src: RTTI (.?AVCDAC_UI_ItemSelect@@)
// p9: event symbols the constructor client.dll:0x16de10 registers for (registration order).
extern CUIEventType g_EventType_DACSelectItemRewardChoice; // src: client.dll:0x10a8e1c (event type at 0x16e315)
extern panorama::CPanoramaSymbol g_Event_DACSelectItemRewardChoice; // src: client.dll:0x10a8e1c
extern panorama::CPanoramaSymbol g_Event_DACItemSelectAcceptChoices; // src: client.dll:0x10a8e28
extern CUIEventType g_EventType_DACClickedDebugItemSelect; // src: client.dll:0x10a8e2c (event type at 0x16e4d9)
extern panorama::CPanoramaSymbol g_Event_DACClickedDebugItemSelect; // src: client.dll:0x10a8e2c
extern panorama::CPanoramaSymbol g_Event_DACToggleItemChoiceVisibility; // src: client.dll:0x10a8e20
extern panorama::CPanoramaSymbol g_Event_DACItemMulligan; // src: client.dll:0x10a8e24
extern panorama::CPanoramaSymbol g_Event_DACUpdateLocalPlayerData; // src: client.dll:0x10a8cac
extern panorama::CPanoramaSymbol g_Event_DACPrivatePlayerStateUpdated; // src: client.dll:0x10a8f24
extern panorama::CPanoramaSymbol g_Event_DACSelectedPlayerChanged; // src: client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_Event_DACDebugToggleItemChoiceRewardPicker; // src: client.dll:0x10a8e18
extern panorama::CPanoramaSymbol g_Event_DACHotkeySelectItemRewardChoice; // src: client.dll:0x10a8e30
extern panorama::CPanoramaSymbol g_Event_DACTimerChanged; // src: client.dll:0x10a8be4

// p9 2026-11-29: real layout from the constructor client.dll:0x16de10 and the factory 0x16dcf0 (0x40 bytes; vtable
// 0xd286c8): +0x20 is the child "ItemChoicesContainer" (was `void* m_pItemContainer`), +0x28 / +0x2c are a flag and a
// 32-bit id (was `void* m_pChoiceList`), +0x38 the child "TimerBar".
struct DACItemDef;

class CDAC_UI_ItemSelect : public panorama::CPanel2D {
public:
    CDAC_UI_ItemSelect(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x16de10
    virtual ~CDAC_UI_ItemSelect() {}

    // Handlers registered by the constructor (guess: names from the events; arguments not declared).
    bool OnSelectItemRewardChoice(int nChoiceSetID, int nChoice); // src: client.dll:0x16e990 event "DACSelectItemRewardChoice" (two arguments: 0x16fee0 passes m_nChoiceSetID and the choice)
    bool OnItemSelectAcceptChoices();           // src: client.dll:0x16e5b0 event "DACItemSelectAcceptChoices"
    bool OnClickedDebugItemSelect(panorama::CPanel2D* pPanel); // src: client.dll:0x16e810 event "DACClickedDebugItemSelect" (one argument: 0x16e810 reads the attribute "itemID" of the panel)
    panorama::CPanel2D* CreateItemChoicePanel(int nChoice, const DACItemDef* pItemDef); // src: client.dll:0x16f600 (str "ItemChoiceRewardPicker_Choice_%u"); guess: name
    bool OnToggleCollapseItemChoices();         // src: client.dll:0x16e5c0 event "DACToggleItemChoiceVisibility"
    bool OnItemMulligan();                      // src: client.dll:0x16e5f0 event "DACItemMulligan"
    bool OnUpdateLocalPlayerData();             // src: client.dll:0x16ee30 events "DACUpdateLocalPlayerData" and "DACPrivatePlayerStateUpdated"
    bool OnSelectedPlayerChanged();             // src: client.dll:0x16ee30 event "DACSelectedPlayerChanged" (same body, folded by the linker)
    void ResetItemChoices(); // src: guess - client.dll:0x16eef0 removes ItemSelectVisible and ShowDebugOptions
    bool OnDebugToggleItemChoiceRewardPicker(); // src: client.dll:0x16e1a0 event "DACDebugToggleItemChoiceRewardPicker"
    bool OnHotkeySelectItemRewardChoice(int nChoice); // src: client.dll:0x16fee0 event "DACHotkeySelectItemRewardChoice" (one argument)
    bool OnTimerChanged();                      // src: client.dll:0x16fa50 event "DACTimerChanged"

    panorama::CPanel2D* m_pItemChoicesContainer; // +0x20 src: child id "ItemChoicesContainer"
    bool m_bChoicesAccepted;      // +0x28 guess: name (set by the "DACItemSelectAcceptChoices" handler 0x16e5b0)
    int32_t m_nChoiceSetID;       // +0x2c guess: name (-1 by default; compared and stored by the update handler 0x16ee30)
    bool m_bCollapseItemChoices;  // +0x30
    panorama::CPanel2D* m_pTimerBar; // +0x38 src: child id "TimerBar"
};
static_assert(offsetof(CDAC_UI_ItemSelect, m_bCollapseItemChoices) == 0x30, "CDAC_UI_ItemSelect::m_bCollapseItemChoices");
static_assert(sizeof(CDAC_UI_ItemSelect) == 0x40, "CDAC_UI_ItemSelect size");

// src: RTTI (.?AVCDAC_UI_UnderlordConfig@@)
// p9: event symbols the constructor client.dll:0x229520 registers for (registration order).
extern panorama::CPanoramaSymbol g_Event_DACUnderlordActivate; // src: client.dll:0x10a95fc
extern panorama::CPanoramaSymbol g_Event_DACUnderlordConfigBrowseTalents; // src: client.dll:0x10a9608
extern panorama::CPanoramaSymbol g_Event_DACUnderlordPlayMonologue; // src: client.dll:0x10a960c
extern panorama::CPanoramaSymbol g_Event_DACUnderlordTabSelect; // src: client.dll:0x10a9610
extern panorama::CPanoramaSymbol g_Event_SwipedTo; // src: client.dll:0x10a9514
extern panorama::CPanoramaSymbol g_Event_DACEventUnderlordUpdated; // src: client.dll:0x10a8afc
extern panorama::CPanoramaSymbol g_Event_DACEventDataUpdated; // src: client.dll:0x10a8b08

// p9 2026-11-29: constructor, destructor and handler declarations added; +0x28 is the child "TalentBrowser" the
// constructor looks up (was `void* m_pSelectionFrame`, no user).  vtable client.dll:0xd540a0, factory 0x229490 (0x38 bytes).
class CDAC_UI_UnderlordConfig : public panorama::CPanel2D {
public:
    CDAC_UI_UnderlordConfig(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x229520
    virtual ~CDAC_UI_UnderlordConfig();

    // Handlers registered by the constructor besides the two declared below (guess: names from the events).
    bool OnUnderlordActivate();            // src: client.dll:0x22a2a0 event "DACUnderlordActivate"
    bool OnUnderlordConfigBrowseTalents(); // src: client.dll:0x22a350 event "DACUnderlordConfigBrowseTalents"
    bool OnUnderlordPlayMonologue();       // src: client.dll:0x22a3c0 event "DACUnderlordPlayMonologue"
    bool OnSwipedTo();                     // src: client.dll:0x22a530 event "SwipedTo"
    bool OnEventDataUpdated(class EventID_t nEventID); // src: client.dll:0x22a1b0 event "DACEventDataUpdated"

    void* m_pPortraitContainer;   // +0x20
    panorama::CPanel2D* m_pTalentBrowser; // +0x28 src: child id "TalentBrowser" (0x22a350 adds the class "ShowTalentBrowser" to it)
    UnderlordID_t m_nUnderlordID; // +0x30 p9: the id value class (.?AV?$CUIEvent2@VUnderlordID_t@@V1@@panorama@@ is the event the handler below
                                  //       serves); it zeroes itself, which is why the constructor loads m_pPanel after this store

    bool OnUnderlordSelected(void* pUnused, uint8_t nSelectedID); // src: client.dll:0x22a380 (registered for "DACEventUnderlordUpdated")
    bool FUN_0022a4e0(int nTab);                                  // src: client.dll:0x22a4e0 (str "TabSelected%d", "TabSelected"; registered for "DACUnderlordTabSelect")
};
static_assert(offsetof(CDAC_UI_UnderlordConfig, m_nUnderlordID) == 0x30, "CDAC_UI_UnderlordConfig::m_nUnderlordID");

// src: RTTI (.?AVCDAC_UI_Popup_Hero@@)
class CDAC_UI_Popup_Hero : public CUI_Popup {
public:
    explicit CDAC_UI_Popup_Hero(panorama::CPanel2D* pParent); // src: client.dll:0x1bb220
    void SetHero(int nHeroID, int nRank); // src: client.dll:0x1bb720; guess: name

    panorama::CPanel2D* m_pHeroImage;            // +0x58 child "HeroImage"
    panorama::CPanel2D* m_pUnitAbilityContainer; // +0x60 child "UnitAbilityContainer"
    panorama::CPanel2D* m_pBodyRightContainer; // +0x68 child "BodyRightContainer" (constructor client.dll:0x1bb220)
    // src: constructor client.dll:0x1bb220 (+0x70 = 0, +0x74 and +0x78 = -1, +0x7c = 1, +0x80 = 0 as 8 bytes);
    //      0x1bd5d0 applies the pending unit with (+0x78, +0x74); guess: names
    bool m_bUnitPending;          // +0x70
    int32_t m_nHeroRank;          // +0x74
    int32_t m_nPendingUnitID;     // +0x78
    bool m_bShowingAbility;       // +0x7c
    int32_t m_nPreviousUnitID;    // +0x80
    int32_t m_nNextUnitID;        // +0x84
    int32_t m_nUnk88;             // +0x88 zeroed by the constructor
    void* m_pUnk90;               // +0x90 zeroed by the constructor
    void* m_pUnk98;               // +0x98 zeroed by the constructor

    bool OnKeyDown(const panorama::KeyData_t& code) override; // slot 8, src: client.dll:0x1bd6c0
    bool OnPreviousHero(); // src: client.dll:0x1bd600 (event symbol 0x10a90f8); guess: name (str "previous_hero_name")
    bool OnNextHero();     // src: client.dll:0x1bd660 (event symbol 0x10a90fc); guess: name (str "next_hero_name")
    bool OnSetHeroRank(int nRank); // src: client.dll:0x1bd550 event "HeroPopupSetHeroRank"
    bool OnShowAbility(); // src: client.dll:0x1bd8a0
    bool OnShowStats();   // src: client.dll:0x1bd8f0
};
static_assert(offsetof(CDAC_UI_Popup_Hero, m_bShowingAbility) == 0x7c, "CDAC_UI_Popup_Hero::m_bShowingAbility");
static_assert(offsetof(CDAC_UI_Popup_Hero, m_nNextUnitID) == 0x84, "CDAC_UI_Popup_Hero::m_nNextUnitID");
static_assert(sizeof(CDAC_UI_Popup_Hero) == 0xa0, "CDAC_UI_Popup_Hero size");
