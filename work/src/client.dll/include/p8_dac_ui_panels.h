#pragma once
// Game UI panel classes (client.dll) whose constructors and factories are reconstructed by worker p8 as single-source
// link-time rows.  Conventions as in p5_dac_ui_panels.h (included for the registration helpers): sizes from the
// factory allocations, event names from the registrar stubs of the event-type globals, child-pointer names from the
// ids the constructors look up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p5_dac_ui_panels.h"

extern panorama::CPanoramaSymbol g_Event_DACPartyMemberToggleType;           // src: client.dll:0x10a9030
extern panorama::CPanoramaSymbol g_Event_DACPartyMemberToggleReady;          // src: client.dll:0x10a9034
extern panorama::CPanoramaSymbol g_Event_DACPartyMemberReportInvalidVersion; // src: client.dll:0x10a9038

// src: RTTI .?AVCDAC_UI_PartyMember@@ (vtable client.dll:0xd34ff8), constructor 0x1ab080, factory 0x1aaff0 (0x38 bytes)
class CDAC_UI_PartyMember : public panorama::CPanel2D {
public:
    CDAC_UI_PartyMember(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1ab080
    virtual ~CDAC_UI_PartyMember();

    bool OnToggleType();           // src: client.dll:0x1ab870
    bool OnToggleReady();          // src: client.dll:0x1ab9c0
    bool OnReportInvalidVersion(); // src: client.dll:0x1abb20

    panorama::CPanel2D* m_pPlayerInfo; // +0x20 child "PlayerInfo"
    void* m_pMember;                   // +0x28 guess: name and type (pointer zeroed by the constructor)
    int32_t m_nMemberIndex;            // +0x30 guess: name (zeroed by the constructor)
};
static_assert(offsetof(CDAC_UI_PartyMember, m_nMemberIndex) == 0x30, "CDAC_UI_PartyMember layout");
static_assert(sizeof(CDAC_UI_PartyMember) == 0x38, "CDAC_UI_PartyMember size");
extern panorama::CPanoramaSymbol g_Event_DACDailyChallengeReroll; // src: client.dll:0x10a8ac4
extern panorama::CPanoramaSymbol g_Event_DACDailyChallengeClaim; // src: client.dll:0x10a8ad0
extern panorama::CPanoramaSymbol g_Event_DACMainUpdate; // src: client.dll:0x10a8f90
extern panorama::CPanoramaSymbol g_Event_DACEventDataUpdated; // src: client.dll:0x10a8b08
extern panorama::CPanoramaSymbol g_Event_DACDailyChallengeRerollFailed; // src: client.dll:0x10a8acc
extern panorama::CPanoramaSymbol g_Event_DACDailyChallengeRerollSuccess; // src: client.dll:0x10a8ac8

// src: RTTI .?AVCDAC_UI_DailyChallenge@@ (vtable client.dll:0xd1b4e0), constructor 0x11bbf0, factory 0x11b470 (0x40 bytes)
class CDAC_UI_DailyChallenge : public panorama::CPanel2D {
public:
    CDAC_UI_DailyChallenge(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x11bbf0

    bool OnReroll(); // src: client.dll:0x11be10
    bool OnClaim(); // src: client.dll:0x11c4a0
    bool OnMainUpdate(); // src: client.dll:0x11c660
    bool OnEventDataUpdated(); // src: client.dll:0x11be00
    bool OnPrivatePlayerStateUpdated(); // src: guess - client.dll:0x11c8f0, registered by BattlePass and ChallengeList
    bool OnRerollFailed(int nResult); // src: client.dll:0x11c900; guess: parameter name (8 refreshes the panel)
    bool OnRerollSuccess(); // src: client.dll:0x11c970
    void Refresh(); // src: client.dll:0x11ca40 guess: name (resets m_Challenge and refills it)

    // guess: type and member names.  One daily-challenge record: client 0x11ca40 resets the 24 bytes at +0x24 as one
    // value before refilling it, and OnClaim (0x11c4a0) sends m_nChallengeID, m_nSequenceID and
    // m_nInstanceID together with m_nEventID in its request.
    struct Challenge_t {
        Challenge_t()
            : m_nSlotID(0), m_nChallengeID(0), m_nSequenceID(0), m_nProgress(0), m_nInstanceID(0),
              m_nRerollsUsed(0), m_bClaimed(false) {}
        uint16_t m_nSlotID;      // +0x00
        uint16_t m_nChallengeID; // +0x02 second value of the claim request
        uint16_t m_nSequenceID;  // +0x04 fourth value of the claim request
        uint32_t m_nProgress;    // +0x08
        uint32_t m_nInstanceID;  // +0x0c third value of the claim request
        uint32_t m_nRerollsUsed; // +0x10 OnReroll (0x11be10) tests it against zero
        bool m_bClaimed;         // +0x14
    };

    uint16_t m_nEventID;     // +0x20 guess: name (first value of the reroll and claim requests)
    Challenge_t m_Challenge; // +0x24
};
static_assert(offsetof(CDAC_UI_DailyChallenge, m_Challenge) == 0x24, "CDAC_UI_DailyChallenge::m_Challenge");
static_assert(sizeof(CDAC_UI_DailyChallenge) == 0x40, "CDAC_UI_DailyChallenge size");

// src: RTTI .?AVCDAC_UI_Synergy_Icon@@ (vtable client.dll:0xd50840), constructor 0x21ab80, factory 0x21aaf0 (0x40 bytes)
class CDAC_UI_Synergy_Icon : public panorama::CPanel2D {
public:
    CDAC_UI_Synergy_Icon(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x21ab80
    virtual ~CDAC_UI_Synergy_Icon() {}
    bool BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties) override; // src: client.dll:0x21acb0

    bool OnShowTooltip(); // src: client.dll:0x21b6f0
    bool OnHideTooltip(); // src: client.dll:0x21b780
    bool OnActivate(); // src: client.dll:0x21b7f0

    int32_t m_nStyle;         // +0x20 guess: name (zero by default; the update at slot 25, 0x21acb0, compares it with 1)
    int32_t m_nSynergyLevel;  // +0x24 "unitcount" at 0x21acb0 (legacy field name)
    int32_t m_nUnitCount;     // +0x28 "benchunitcount" at 0x21acb0 (legacy field name)
    bool m_bShowBars;         // +0x2c guess: name (true by default; tested by the update 0x21acb0)
    bool m_bTooltipEnabled;   // +0x2d guess: name (true by default; the show-tooltip handler does nothing when clear)
    bool m_bHighlighted;      // +0x2e guess: name (false by default; the show-tooltip handler passes it on)
    int32_t m_nBarCount;      // +0x30 guess: name (zero by default)
    int32_t m_nPlayerSlot;    // +0x34 guess: name (-1 by default)
    PlayerSlot_t m_PlayerSlot; // +0x38 player whose synergy the icon shows: the PlayerSlot_t argument of DACShowSynergyTooltip /
                               //       DACShowSynergyPopup (0x21b710, 0x21b857). Self-zeroing id class: its zero store is
                               //       emitted ahead of the plain zero members, as shipped.
    EUnitKeyword m_eKeyword;   // +0x3c the synergy keyword: first argument of DACShowSynergyTooltip / DACShowSynergyPopup and
                               //       the argument of DACShowSynergyHighlight (0x21b715, 0x21b7c7); not set by the constructor
};
static_assert(offsetof(CDAC_UI_Synergy_Icon, m_eKeyword) == 0x3c, "CDAC_UI_Synergy_Icon layout");
static_assert(sizeof(CDAC_UI_Synergy_Icon) == 0x40, "CDAC_UI_Synergy_Icon size");
