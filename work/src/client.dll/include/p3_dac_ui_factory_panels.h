#pragma once
// Game UI panel classes whose constructors are inlined into their panel factories (client.dll), continued from
// p2_dac_ui_factory_panels.h (same conventions: sizes from the factory allocations, event names from the registrar
// stubs of the event-type globals, child names from the id strings the constructors look up).
#include "p2_dac_ui_factory_panels.h"
#include "../../../include/source2/dac_shareddefs.h" // UnderlordID_t

// guess: type name (Valve's PartyID_t is a 64-bit party id; the protobuf party messages carry `fixed64 party_id`).
// An 8-byte id class with a zeroing default constructor and a trivial destructor: CDAC_UI_PartyInvite's constructor
// stores one 64-bit zero for it before the layout is loaded (a plain integer member does not give that store order,
// and the Steamworks CSteamID default constructor clears its bit-fields one by one, as 21 other places of this
// module show, so it is not a CSteam ID).
class PartyID_t {
public:
    PartyID_t() : m_ulPartyID(0) {}
    uint64_t m_ulPartyID;
};
static_assert(sizeof(PartyID_t) == 8, "PartyID_t size");

extern panorama::CPanoramaSymbol g_Event_DACPartyInviteAccept; // src: client.dll:0x10a9024 (CUIPanelEvent0)
extern panorama::CPanoramaSymbol g_Event_DACPartyInviteReject; // src: client.dll:0x10a9028 (CUIPanelEvent0)

// src: RTTI .?AVCDAC_UI_PartyInvite@@ (vtable client.dll:0xd35278), factory client.dll:0x1aa290 (0x30 bytes)
class CDAC_UI_PartyInvite : public panorama::CPanel2D {
public:
    CDAC_UI_PartyInvite(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pPartyMembers(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_party_invite.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACPartyInviteAccept, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_PartyInvite::OnPartyInviteAccept));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACPartyInviteReject, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_PartyInvite::OnPartyInviteReject));
        panorama::IUIPanel* pPartyMembers = m_pPanel->FindChildInLayoutFileRequired("PartyMembers");
        m_pPartyMembers = pPartyMembers ? static_cast<panorama::CPanel2D*>(pPartyMembers->ClientPtr()) : nullptr;
    }
    virtual ~CDAC_UI_PartyInvite() {}

    bool OnPartyInviteAccept(); // src: client.dll:0x1aaa10
    bool OnPartyInviteReject(); // src: client.dll:0x1aaa40

    // guess: member name. Both handlers pass it on as a 64-bit value with the accept / reject request
    // (client.dll:0xff640, str "Accept Party Invite - In Party").
    PartyID_t m_PartyID;                 // +0x20
    panorama::CPanel2D* m_pPartyMembers; // +0x28 child "PartyMembers"
};
static_assert(offsetof(CDAC_UI_PartyInvite, m_pPartyMembers) == 0x28, "CDAC_UI_PartyInvite::m_pPartyMembers");
static_assert(sizeof(CDAC_UI_PartyInvite) == 0x30, "CDAC_UI_PartyInvite size");

extern panorama::CPanoramaSymbol g_Event_DACCarouselMoveLeft;  // src: client.dll:0x10a8544 (CUIEvent1<int>)
extern panorama::CPanoramaSymbol g_Event_DACCarouselMoveRight; // src: client.dll:0x10a8548 (CUIEvent1<int>)

// src: RTTI .?AVDACCarousel@@ (vtable client.dll:0xd0fd38), factory client.dll:0x092130 (0x30 bytes)
// Layout and handlers are evidenced; the factory itself is PARKED (the shipped code reads g_pUIEngine before the
// vtable / member stores, this constructor form reads it after them).
class DACCarousel : public panorama::CPanel2D {
public:
    DACCarousel(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_bConstructed(false), m_pCarousel(nullptr)
    {
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACCarouselMoveLeft, this,
                                              panorama::UtlMakeDelegate(this, &DACCarousel::OnCarouselMoveLeft));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACCarouselMoveRight, this,
                                              panorama::UtlMakeDelegate(this, &DACCarousel::OnCarouselMoveRight));
        m_bConstructed = true;
    }
    virtual ~DACCarousel() {}
    virtual void OnInitializedFromLayout() override; // src: client.dll:0x092690 (creates "LeftButton", "Carousel", "RightButton")

    bool OnCarouselMoveLeft(int nSteps);  // src: client.dll:0x092a60
    bool OnCarouselMoveRight(int nSteps); // src: client.dll:0x092ba0

    bool m_bConstructed;             // +0x20 guess: name (false until the constructor has run; OnInitializedFromLayout
                                     //       0x092690 returns at once while it is false)
    panorama::CPanel2D* m_pCarousel; // +0x28 child "Carousel" (created in OnInitializedFromLayout)
};
static_assert(offsetof(DACCarousel, m_pCarousel) == 0x28, "DACCarousel::m_pCarousel");
static_assert(sizeof(DACCarousel) == 0x30, "DACCarousel size");

// src: RTTI .?AVCAbilityTooltipPanel@@ (vtable client.dll:0xd0ffb8), factory client.dll:0x091220 (0x30 bytes)
class CAbilityTooltipPanel : public panorama::CPanel2D {
public:
    CAbilityTooltipPanel(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pAbilityDesc(nullptr), m_pAbilityStat(nullptr)
    {
    }
    virtual void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // src: client.dll:0x0912f0

    panorama::CPanel2D* m_pAbilityDesc; // +0x20 child "AbilityDesc" (looked up in 0x0912f0)
    panorama::CPanel2D* m_pAbilityStat; // +0x28 child "AbilityStat"
};
static_assert(offsetof(CAbilityTooltipPanel, m_pAbilityStat) == 0x28, "CAbilityTooltipPanel::m_pAbilityStat");
static_assert(sizeof(CAbilityTooltipPanel) == 0x30, "CAbilityTooltipPanel size");

extern panorama::CPanoramaSymbol g_Event_DACTalentBrowserClick;       // src: client.dll:0x10a9538 (CUIEvent0)
extern panorama::CPanoramaSymbol g_Event_DACTalentBrowserChangeRound; // src: client.dll:0x10a953c (CUIEvent1<int>)
extern panorama::CPanoramaSymbol g_Event_SwipedToPanel;               // src: client.dll:0x10a9518 (CUIPanelEvent0)

// src: RTTI .?AVCDAC_UI_TalentBrowser@@ (vtable client.dll:0xd4f8b8), factory client.dll:0x21c240 (0x30 bytes).
//      +0x28 is UnderlordID_t (1-byte zero-initialized ID class from dac_shareddefs.h; stored by SetUnderlord 0x21c960
//      from 0x229aec where the same byte + 1000 indexes the underlord unit def, and passed to 0x697c10 at 0x21cb7d).
class CDAC_UI_TalentBrowser : public panorama::CPanel2D {
public:
    CDAC_UI_TalentBrowser(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pTalentOptions(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_talent_browser.xml", false, false);
        panorama::IUIPanel* pTalentOptions = m_pPanel->FindChildInLayoutFileRequired("TalentOptions");
        m_pTalentOptions = pTalentOptions ? static_cast<panorama::CPanel2D*>(pTalentOptions->ClientPtr()) : nullptr;
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACTalentBrowserClick, panorama::UtlMakeDelegate(this, &CDAC_UI_TalentBrowser::OnTalentBrowserClick));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(
                g_Event_DACTalentBrowserChangeRound, this,
                panorama::UtlMakeDelegate(this, &CDAC_UI_TalentBrowser::OnTalentBrowserChangeRound));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_SwipedToPanel, panorama::UtlMakeDelegate(this, &CDAC_UI_TalentBrowser::OnSwipedToPanel));
    }
    virtual ~CDAC_UI_TalentBrowser() {}

    void SetUnderlord(UnderlordID_t unUnderlordID); // src: client.dll:0x21c960 guess: name

    bool OnTalentBrowserClick();                                                 // src: client.dll:0x21cd70
    bool OnTalentBrowserChangeRound(int nDirection);                             // src: client.dll:0x21cd90
    bool OnSwipedToPanel(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x21ce30

    panorama::CPanel2D* m_pTalentOptions; // +0x20 child "TalentOptions"
    UnderlordID_t m_unUnderlordID;        // +0x28 stored by SetUnderlord (0x21c960, called from 0x229aec)
};
static_assert(offsetof(CDAC_UI_TalentBrowser, m_unUnderlordID) == 0x28, "CDAC_UI_TalentBrowser::m_unUnderlordID");
static_assert(sizeof(CDAC_UI_TalentBrowser) == 0x30, "CDAC_UI_TalentBrowser size");

// guess: type name. The argument of DACMatchStateChanged handlers: a plain (non-protobuf) match state record passed
// by reference (the CDAC_UI_PuzzleIntro handler client.dll:0x1d9440 reads the ints at +0x4 and +0x10).
struct DACMatchStateChange_t;
extern panorama::CPanoramaSymbol g_Event_DACMatchStateChanged; // src: client.dll:0x10a8f10
extern panorama::CPanoramaSymbol g_Event_DACPuzzleIntroBegin;  // src: client.dll:0x10a92ec (CUIEvent0)

// src: RTTI .?AVCDAC_UI_PuzzleIntro@@ (vtable client.dll:0xd44c20), factory client.dll:0x1d9130 (0x20 bytes)
class CDAC_UI_PuzzleIntro : public panorama::CPanel2D {
public:
    CDAC_UI_PuzzleIntro(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_puzzle_intro.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACMatchStateChanged, panorama::UtlMakeDelegate(this, &CDAC_UI_PuzzleIntro::OnMatchStateChanged));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACPuzzleIntroBegin, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_PuzzleIntro::OnPuzzleIntroBegin));
    }
    virtual ~CDAC_UI_PuzzleIntro() {}

    bool OnMatchStateChanged(const DACMatchStateChange_t& state); // src: client.dll:0x1d9440
    bool OnPuzzleIntroBegin();                                    // src: client.dll:0x1d9570
};
static_assert(sizeof(CDAC_UI_PuzzleIntro) == 0x20, "CDAC_UI_PuzzleIntro size");

extern panorama::CPanoramaSymbol g_Event_DACHoverSellUnitBar;    // src: client.dll:0x10a9420 (CUIEvent1<bool>)
extern panorama::CPanoramaSymbol g_Event_DACHoverSellUnitButton; // src: client.dll:0x10a9424 (CUIEvent1<bool>)

// src: RTTI .?AVCDAC_UI_SellUnitBar@@ (vtable client.dll:0xd49f30), factory client.dll:0x1fb1b0 (0x20 bytes)
class CDAC_UI_SellUnitBar : public panorama::CPanel2D {
public:
    CDAC_UI_SellUnitBar(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_sell_unit_bar.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACHoverSellUnitBar, panorama::UtlMakeDelegate(this, &CDAC_UI_SellUnitBar::OnHoverSellUnitBar));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACHoverSellUnitButton,
                panorama::UtlMakeDelegate(this, &CDAC_UI_SellUnitBar::OnHoverSellUnitButton));
        m_pPanel->SetAcceptsInput(true);
    }
    virtual ~CDAC_UI_SellUnitBar() {}

    bool OnHoverSellUnitBar(bool bHovered);    // src: client.dll:0x1fb6e0
    bool OnHoverSellUnitButton(bool bHovered); // src: client.dll:0x1fb6f0 (class "Hovered")
};
static_assert(sizeof(CDAC_UI_SellUnitBar) == 0x20, "CDAC_UI_SellUnitBar size");

class CMsgPublicPlayerState;    // dac_gamemessages.pb.h
class item_definition_index_t; // client_panorama_uievent_factories_ext.h

// src: RTTI .?AVCDAC_UI_TalentCard@@ (vtable client.dll:0xd4f638), factory client.dll:0x21cfa0 (0x20 bytes)
class CDAC_UI_TalentCard : public panorama::CPanel2D {
public:
    CDAC_UI_TalentCard(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_talent_card.xml", false, false);
    }
    virtual ~CDAC_UI_TalentCard() {}

    void SetTalent(item_definition_index_t nTalentItemDef, const CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x21d080 guess: name
};
static_assert(sizeof(CDAC_UI_TalentCard) == 0x20, "CDAC_UI_TalentCard size");

extern panorama::CPanoramaSymbol g_Event_DACAssignMapProp; // src: client.dll:0x10a8ed0

// src: RTTI .?AVCDAC_UI_MapPropList@@ (vtable client.dll:0xd27930), factory client.dll:0x1839a0 (0x28 bytes)
class CDAC_UI_MapPropList : public panorama::CPanel2D {
public:
    CDAC_UI_MapPropList(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pPropListContainer(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_map_prop_list.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACAssignMapProp, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_MapPropList::OnAssignMapProp));
        panorama::IUIPanel* pPropListContainer = m_pPanel->FindChildInLayoutFileRequired("PropListContainer");
        m_pPropListContainer =
            pPropListContainer ? static_cast<panorama::CPanel2D*>(pPropListContainer->ClientPtr()) : nullptr;
    }

    void RefreshProps(); // src: guess - client.dll:0x183b00 rebuilds MapPropItem children
    bool OnAssignMapProp(); // src: client.dll:0x184430 (the body uses no argument; guess: no event arguments)

    panorama::CPanel2D* m_pPropListContainer; // +0x20 child "PropListContainer"
};
static_assert(offsetof(CDAC_UI_MapPropList, m_pPropListContainer) == 0x20, "CDAC_UI_MapPropList::m_pPropListContainer");
static_assert(sizeof(CDAC_UI_MapPropList) == 0x28, "CDAC_UI_MapPropList size");

// src: RTTI .?AVCDAC_UI_Rewards_About@@ (vtable client.dll:0xd437b0), factory client.dll:0x1e5b10 (0x28 bytes)
class CDAC_UI_Rewards_About : public panorama::CPanel2D {
public:
    CDAC_UI_Rewards_About(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pDynamicRewardsContainer(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_rewards_about.xml", false, false);
        panorama::IUIPanel* pContainer = m_pPanel->FindChildInLayoutFileRequired("DynamicRewardsContainer");
        m_pDynamicRewardsContainer = pContainer ? static_cast<panorama::CPanel2D*>(pContainer->ClientPtr()) : nullptr;
        UpdateRewards();
    }

    void UpdateRewards(); // src: client.dll:0x1e5be0; guess: name (fills the container; returns at once without it)

    panorama::CPanel2D* m_pDynamicRewardsContainer; // +0x20 child "DynamicRewardsContainer"
};
static_assert(offsetof(CDAC_UI_Rewards_About, m_pDynamicRewardsContainer) == 0x20, "m_pDynamicRewardsContainer");
static_assert(sizeof(CDAC_UI_Rewards_About) == 0x28, "CDAC_UI_Rewards_About size");

class CDAC_UI_Synergy_Icon_NoBars;

// src: RTTI .?AVCDAC_UI_Synergy_Capsule@@ (vtable client.dll:0xd50338, 80 slots), factory client.dll:0x21bbe0 (0x40 bytes)
class CDAC_UI_Synergy_Capsule : public panorama::CPanel2D {
public:
    CDAC_UI_Synergy_Capsule(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_synergy_capsule.xml", false, false);
        for (int i = 0; i < 4; ++i)
            m_pIcons[i] = nullptr;
    }
    virtual ~CDAC_UI_Synergy_Capsule() {}
    // slot 79 (the class's own virtual), client.dll:0x21bea0: reads "keyword1".."keyword4" from a parsed
    // property list and fills the icons. guess: name and return type.
    virtual bool SetKeywordsFromProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties);
    // src: client.dll:0x21bca0, called with DACUnitDef::m_vecKeywords (0x1bbb26, 0x9ee32). guess: name
    void SetKeywords(const CUtlVectorFixed<int32_t, 4>& vecKeywords, PlayerSlot_t playerSlot);

    CDAC_UI_Synergy_Icon_NoBars* m_pIcons[4]; // +0x20 children "Icon%d" (walked as an array of four in 0x21bea0)
};
static_assert(offsetof(CDAC_UI_Synergy_Capsule, m_pIcons) == 0x20, "CDAC_UI_Synergy_Capsule::m_pIcons");
static_assert(sizeof(CDAC_UI_Synergy_Capsule) == 0x40, "CDAC_UI_Synergy_Capsule size");

extern panorama::CPanoramaSymbol g_Event_DACGACUpdated; // src: client.dll:0x10aecc0 (CUIEvent0)

// src: RTTI .?AVCDAC_UI_Rank_Icon@@ (vtable client.dll:0xd45170), factory client.dll:0x1e1800 (0x48 bytes); property
//      names from the BSetProperties override client.dll:0x1e1910 ("majorrank", "minorrank", "leaderboardposition",
//      "iconstyle" = "standalone" / "miniprofile", "notooltip", "ranktype" = "standard" / "duos" / "turbo",
//      "hideminorrank").
class CDAC_UI_Rank_Icon : public panorama::CPanel2D {
public:
    CDAC_UI_Rank_Icon(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID),
          m_eIconStyle(0),
          m_nMajorRank(-1),
          m_nMinorRank(-1),
          m_nLeaderboardPosition(0),
          m_bShowTooltip(true),
          m_unAccountID(0),
          m_bRankFromProperties(false),
          m_eRankType(1),
          m_bHideMinorRank(false)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_rank_icon.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(g_Event_DACGACUpdated,
                                                   panorama::UtlMakeDelegate(this, &CDAC_UI_Rank_Icon::OnGACUpdated));
        OnGACUpdated();
    }
    virtual ~CDAC_UI_Rank_Icon();
    virtual bool BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties) override; // src: client.dll:0x1e1910

    void UpdateRankIcon(); // src: guess - client.dll:0x1e1ce0 refreshes the rank classes and images
    bool OnGACUpdated(); // src: client.dll:0x1e2040

    // guess: name. Expanded in client.dll:0x1cda30.
    void SetRank(int nMajorRank, int nMinorRank) {
        if (m_nMajorRank != nMajorRank || m_nMinorRank != nMinorRank) {
            m_nMajorRank = nMajorRank;
            m_nMinorRank = nMinorRank;
            m_pPanel->Unk_334();
        }
    }

    // guess: names. Expanded in client.dll:0x1e2040.
    void ClearRank() {
        if (m_nMajorRank >= 0 || m_nMinorRank >= 0) {
            m_nMajorRank = -1;
            m_nMinorRank = -1;
            m_pPanel->Unk_334();
        }
    }
    void SetLeaderboardPosition(int nPosition) {
        if (m_nLeaderboardPosition != nPosition) {
            m_nLeaderboardPosition = nPosition;
            m_pPanel->Unk_334();
        }
    }

    int32_t m_eIconStyle;           // +0x20 "iconstyle": 0 "standalone", 1 "miniprofile"
    int32_t m_nMajorRank;           // +0x24 "majorrank"
    int32_t m_nMinorRank;           // +0x28 "minorrank"
    int32_t m_nLeaderboardPosition; // +0x2c "leaderboardposition"
    bool m_bShowTooltip;            // +0x30 guess: name (starts true; written by the "notooltip" property)
    uint32_t m_unAccountID;         // +0x34 guess: name (compared in OnGACUpdated 0x1e2040 before the rank refresh)
    bool m_bRankFromProperties;     // +0x38 guess: name (OnGACUpdated returns at once when it is set)
    int32_t m_eRankType;            // +0x3c "ranktype": 1 "standard", 2 "duos", 3 "turbo"
    bool m_bHideMinorRank;          // +0x40 "hideminorrank"
};
static_assert(offsetof(CDAC_UI_Rank_Icon, m_eRankType) == 0x3c, "CDAC_UI_Rank_Icon::m_eRankType");
static_assert(sizeof(CDAC_UI_Rank_Icon) == 0x48, "CDAC_UI_Rank_Icon size");

extern panorama::CPanoramaSymbol g_Event_DACHoverSendUnitBar;    // src: client.dll:0x10a942c (CUIEvent1<bool>)
extern panorama::CPanoramaSymbol g_Event_DACHoverSendUnitButton; // src: client.dll:0x10a9430 (CUIEvent1<bool>)
extern panorama::CPanoramaSymbol g_Event_DragEnter;              // src: client.dll:0x104c388 (registrar 0x66760, str "DragEnter")
extern panorama::CPanoramaSymbol g_Event_DragLeave;              // src: client.dll:0x104c390 (registrar 0x667c0, str "DragLeave")

class CMsgPublicPlayerState; // dac_gamemessages.pb.h

// guess: names. src: the results of client.dll:0x1fc5d0
enum ESendUnitResult_t {
    k_eSendUnit_Allowed = 0,
    k_eSendUnit_NotAllowed = 1,
    k_eSendUnit_CannotAfford = 2,       // class "CantAffordSending", client.dll:0x1fc2bc
    k_eSendUnit_TeammateBenchFull = 3,
};

// src: RTTI .?AVCDAC_UI_SendUnitBar@@ (vtable client.dll:0xd49cb0), factory client.dll:0x1fb730 (0x28 bytes)
class CDAC_UI_SendUnitBar : public panorama::CPanel2D {
public:
    CDAC_UI_SendUnitBar(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pTeammate(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_send_unit_bar.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACHoverSendUnitBar, panorama::UtlMakeDelegate(this, &CDAC_UI_SendUnitBar::OnHoverSendUnitBar));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACHoverSendUnitButton,
                panorama::UtlMakeDelegate(this, &CDAC_UI_SendUnitBar::OnHoverSendUnitButton));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DragEnter, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_SendUnitBar::OnDragEnter));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DragLeave, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_SendUnitBar::OnDragLeave));
        m_pPanel->SetAcceptsInput(true);
        UpdateTeammate();
        UpdateVisibility();
    }
    virtual ~CDAC_UI_SendUnitBar() {}

    bool OnHoverSendUnitBar(bool bHovered);    // src: client.dll:0x1fc170
    bool OnHoverSendUnitButton(bool bHovered); // src: client.dll:0x1fc180 (class "Hovered")
    // guess: second parameter (the dragged panel); the bodies only compare the first handle with the invalid handle.
    bool OnDragEnter(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel,
                     const panorama::CPanelPtr<panorama::IUIPanel>& pDraggedPanel); // src: client.dll:0x1fbd00
    bool OnDragLeave(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel,
                     const panorama::CPanelPtr<panorama::IUIPanel>& pDraggedPanel); // src: client.dll:0x1fbe10
    void UpdateTeammate();   // src: client.dll:0x1fbf20; guess: name (looks up the object stored at +0x20)
    // guess: name and results. Whether the player may send this unit to the teammate.
    ESendUnitResult_t CanSendUnit(int nUnitEntIndex); // src: client.dll:0x1fc5d0
    ESendUnitResult_t CanSendShopUnit(int nShopSlot); // src: client.dll:0x1fc2e0; guess: name (a unit of the shop)
    void UpdateVisibility(); // src: client.dll:0x1fc1c0; guess: name (acts only in game mode 3)

    const CMsgPublicPlayerState* m_pTeammate; // +0x20 guess: name (found by 0x1fbf20)
};
static_assert(offsetof(CDAC_UI_SendUnitBar, m_pTeammate) == 0x20, "CDAC_UI_SendUnitBar::m_pTeammate");
static_assert(sizeof(CDAC_UI_SendUnitBar) == 0x28, "CDAC_UI_SendUnitBar size");
