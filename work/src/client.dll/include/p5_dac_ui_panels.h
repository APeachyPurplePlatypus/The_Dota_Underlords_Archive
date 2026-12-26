#pragma once
// Game UI panel classes (client.dll) whose constructors, factories and destructors are reconstructed by worker p5.
// Conventions as in p2_/p3_dac_ui_factory_panels.h: sizes from the factory allocations, event names from the
// registrar stubs of the event-type globals, child-pointer names from the ids the constructors look up.
// A source that includes this header defines PANORAMA_GAME_INLINE_NEW (and SOURCE2_NO_GLOBAL_DELETE when it also
// holds a deleting destructor) first.
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/client_panorama_uievent_factories_ext.h" // EventID_t

// Event registration helpers (guess: names and exact signatures; the public panorama SDK registers handlers through
// macros that end in such inline functions).  Evidence that the engine test, the by-value symbol and the delegate
// belong to an inlined callee and not to the constructor statement itself: out-of-line constructors keep one stack
// slot per registration for the symbol and for the delegate (client 0x23ac70: six symbol slots, six delegate slots),
// which statement-level temporaries of one function do not get.
template <class T, typename... Args>
inline void RegisterEventHandler(panorama::CPanoramaSymbol symEvent, panorama::IUIPanelClient* pPanel, T* pObject,
                                 bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterEventHandler(symEvent, pPanel, panorama::UtlMakeDelegate(pObject, pfnHandler));
}
template <class T, typename... Args>
inline void RegisterForUnhandledEvent(panorama::CPanoramaSymbol symEvent, T* pObject, bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterForUnhandledEvent(symEvent, panorama::UtlMakeDelegate(pObject, pfnHandler));
}

extern panorama::CPanoramaSymbol g_Event_DACHideVSScreen;      // src: client.dll:0x10a96ec
extern panorama::CPanoramaSymbol g_Event_DACShowVSScreen;      // src: client.dll:0x10a96e8
extern panorama::CPanoramaSymbol g_Event_DACForceHideVSScreen; // src: client.dll:0x10a968c
extern panorama::CPanoramaSymbol g_Event_DACForceShowVSScreen; // src: client.dll:0x10a9688
extern panorama::CPanoramaSymbol g_Event_DACMatchStateChanged; // src: client.dll:0x10a8f10
extern panorama::CPanoramaSymbol g_Event_DACClosePopOvers;     // src: client.dll:0x10a8d54

#include "../../../include/source2/client_ui_vs_screen.h" // CDAC_UI_VSScreen

extern panorama::CPanoramaSymbol g_Event_DACEventCurrencyUpdated; // src: client.dll:0x10a8b14

// src: RTTI .?AVCDAC_UI_Poster_Prestige_Level@@ (vtable client.dll:0xd45670), factory client.dll:0x1d4450 (0x28 bytes)
class CDAC_UI_Poster_Prestige_Level : public panorama::CPanel2D {
public:
    CDAC_UI_Poster_Prestige_Level(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_nPlayerSlot(-1)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_poster_prestige_level.xml", false, false);
        m_nPlayerSlot = 0;
        OnEventCurrencyUpdated(EventID_t(), 0);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACEventCurrencyUpdated,
                panorama::UtlMakeDelegate(this, &CDAC_UI_Poster_Prestige_Level::OnEventCurrencyUpdated));
    }
    virtual ~CDAC_UI_Poster_Prestige_Level();

    // Refreshes the shown level from the player's record; also called once by the constructor with (0, 0).
    // src: client.dll:0x1d4540; argument types from the event's type descriptors (registrar 0xa9f0).
    bool OnEventCurrencyUpdated(EventID_t nEventID, EventCurrencyID_t nCurrencyID);

    int32_t m_nPlayerSlot; // +0x20 guess: name (-1, then 0; 0x1d4540 looks its low byte up in the player map 0x115a400)
};
static_assert(sizeof(CDAC_UI_Poster_Prestige_Level) == 0x28, "CDAC_UI_Poster_Prestige_Level size");

extern panorama::CPanoramaSymbol g_Event_DACSynergyIconShowTooltip; // src: client.dll:0x10a9520
extern panorama::CPanoramaSymbol g_Event_DACSynergyIconHideTooltip; // src: client.dll:0x10a9524
extern panorama::CPanoramaSymbol g_Event_DACSynergyIconActivate;    // src: client.dll:0x10a9528

// guess: type name.  A one-byte synergy (alliance keyword) id with a zeroing default constructor: the constructor of
// CDAC_UI_Synergy_Icon_NoBars (client 0x21b920) gets the shipped store order only when the +0x20 member zeroes
// itself (class member), not with a plain byte set in the initialiser list.
class DACSynergyID_t {
public:
    DACSynergyID_t() : m_nValue(0) {}
    uint8_t m_nValue;
};
static_assert(sizeof(DACSynergyID_t) == 1, "DACSynergyID_t size");

// src: RTTI .?AVCDAC_UI_Synergy_Icon_NoBars@@ (vtable client.dll:0xd505c0), constructor 0x21b920, factory 0x21b890
//      (0x30 bytes)
class CDAC_UI_Synergy_Icon_NoBars : public panorama::CPanel2D {
public:
    CDAC_UI_Synergy_Icon_NoBars(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x21b920
    virtual ~CDAC_UI_Synergy_Icon_NoBars() {}

    bool OnSynergyIconShowTooltip(); // src: client.dll:0x21ba40
    bool OnSynergyIconHideTooltip(); // src: client.dll:0x21bad0
    bool OnSynergyIconActivate();    // src: client.dll:0x21bb40

    PlayerSlot_t m_PlayerSlot; // +0x20 player whose synergy the icon shows: the PlayerSlot_t argument of DACShowSynergyTooltip /
                               //       DACShowSynergyPopup (0x21ba5b, 0x21bba7); self-zeroing id class
    EUnitKeyword m_eKeyword;   // +0x24 the synergy keyword: first argument of DACShowSynergyTooltip / DACShowSynergyPopup and the
                               //       argument of DACShowSynergyHighlight (0x21ba63, 0x21ba98); not set by the constructor
    bool m_bTooltipEnabled;  // +0x28 guess: name (true by default; the show-tooltip handler does nothing when clear)
};
static_assert(offsetof(CDAC_UI_Synergy_Icon_NoBars, m_bTooltipEnabled) == 0x28, "CDAC_UI_Synergy_Icon_NoBars layout");
static_assert(sizeof(CDAC_UI_Synergy_Icon_NoBars) == 0x30, "CDAC_UI_Synergy_Icon_NoBars size");
