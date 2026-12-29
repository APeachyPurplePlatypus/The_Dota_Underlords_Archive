// src: RTTI .?AVCDAC_UI_Hud@@ (client.dll:0x14e700 constructor calls at 0x150478..0x150c42)
//      str ("DACShowHudZoo" 0x10a8cd8, "DACHideHudZoo" 0x10a8cdc, "DACIntroStarted" 0x10a8cc8,
//           "DACIntroFinished" 0x10a8ccc, "DACShowMenuButtons" 0x10a8ce8, "DACToggleMenuButtons" 0x10a8cec,
//           "DACHideMenuButtons" 0x10a8cf0, "DACReturnToDashboard" 0x10a8f2c, "DACShowHeropediaPopup" 0x10a8d14,
//           "DACShowSynergyHighlight" 0x10a8d10, "DACShowLeaderboardTab" 0x10a8d20,
//           "DropDownSelectionChanged" 0x104cde0, "DACToggleFlipBoard" 0x10a8d58,
//           "DACFinishEndGame" 0x10a8d84, "StyleClassesChanged" 0x104c14c, "DACUpdateShopGold" 0x10a8d98).
// Reconstructed CDAC_UI_Hud self-panel Panorama event handler registrars (16 x 129 B = 2,064 B):
//   client.dll:0x18cea0, 0x18cf30, 0x18cfc0, 0x18d050, 0x18d0e0, 0x18d170, 0x18d200, 0x18d290,
//   0x18d320, 0x18d3b0, 0x18d440, 0x18dad0, 0x18e060, 0x18e1f0, 0x18e300, 0x18e5b0.
// Built with /GL LTCG: caller passes each global CPanoramaSymbol so MSVC /GL constant-propagates
// the symbol into each registrar while keeping the parameter home slot for the by-value copy.
// Area game: --profile valve --toolset 14.29.30148 -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"
#include "source2/tier1/utldelegate.h"

// Authentic event symbol globals (src: client.dll dynamic initializers 0x00f1a0..0x010a30, panorama panel events).
extern panorama::CPanoramaSymbol g_Event_DACShowHudZoo;            // src: client.dll:0x10a8cd8
extern panorama::CPanoramaSymbol g_Event_DACHideHudZoo;            // src: client.dll:0x10a8cdc
extern panorama::CPanoramaSymbol g_Event_DACIntroStarted;          // src: client.dll:0x10a8cc8
extern panorama::CPanoramaSymbol g_Event_DACIntroFinished;         // src: client.dll:0x10a8ccc
extern panorama::CPanoramaSymbol g_Event_DACShowMenuButtons;       // src: client.dll:0x10a8ce8
extern panorama::CPanoramaSymbol g_Event_DACToggleMenuButtons;     // src: client.dll:0x10a8cec
extern panorama::CPanoramaSymbol g_Event_DACHideMenuButtons;       // src: client.dll:0x10a8cf0
extern panorama::CPanoramaSymbol g_Event_DACReturnToDashboard;     // src: client.dll:0x10a8f2c
extern panorama::CPanoramaSymbol g_Event_DACShowHeropediaPopup;    // src: client.dll:0x10a8d14
extern panorama::CPanoramaSymbol g_Event_DACShowSynergyHighlight;  // src: client.dll:0x10a8d10
extern panorama::CPanoramaSymbol g_Event_DACShowLeaderboardTab;    // src: client.dll:0x10a8d20
extern panorama::CPanoramaSymbol g_Event_DropDownSelectionChanged; // src: client.dll:0x104cde0
extern panorama::CPanoramaSymbol g_Event_DACToggleFlipBoard;       // src: client.dll:0x10a8d58
extern panorama::CPanoramaSymbol g_Event_DACFinishEndGame;         // src: client.dll:0x10a8d84
extern panorama::CPanoramaSymbol g_Event_StyleClassesChanged;      // src: client.dll:0x104c14c
extern panorama::CPanoramaSymbol g_Event_DACUpdateShopGold;        // src: client.dll:0x10a8d98

using HudSelfEventHandlerFn = bool (CDAC_UI_Hud::*)();

template <class X, typename R, typename... Args>
static inline panorama::CUtlAbstractDelegate MakeHudSelfDelegate(X* pThis, R (X::* const & pfn)(Args...)) {
    typedef void (utldelegate::GenericClass::*GenericMemFuncType)();
    GenericMemFuncType pBoundFunc = nullptr;
    utldelegate::GenericClass* pObj = utldelegate::SimplifyMemFunc<sizeof(pfn)>::Convert(pThis, pfn, pBoundFunc);
    union {
        GenericMemFuncType m_pfn;
        void* m_pCode;
    } u;
    u.m_pfn = pBoundFunc;
    return panorama::CUtlAbstractDelegate(pObj, u.m_pCode);
}

#define DEFINE_HUD_SELF_EVENT_REGISTRAR(EventName)                                                                     \
    void RegisterHudEvent_##EventName(const panorama::CPanoramaSymbol& sym, CDAC_UI_Hud* pHud,                         \
                                      const HudSelfEventHandlerFn& pfn) {                                              \
        panorama::IUIEngine* pEngine = g_pUIEngine;                                                                    \
        if (pEngine) {                                                                                                 \
            pEngine->RegisterEventHandler(sym, pHud, MakeHudSelfDelegate(pHud, pfn));                                  \
        }                                                                                                              \
    }

DEFINE_HUD_SELF_EVENT_REGISTRAR(DACShowHudZoo)            // src: client.dll:0x18cea0
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACHideHudZoo)            // src: client.dll:0x18cf30
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACIntroStarted)          // src: client.dll:0x18cfc0
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACIntroFinished)         // src: client.dll:0x18d050
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACShowMenuButtons)       // src: client.dll:0x18d0e0
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACToggleMenuButtons)     // src: client.dll:0x18d170
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACHideMenuButtons)       // src: client.dll:0x18d200
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACReturnToDashboard)     // src: client.dll:0x18d290
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACShowHeropediaPopup)    // src: client.dll:0x18d320
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACShowSynergyHighlight)  // src: client.dll:0x18d3b0
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACShowLeaderboardTab)    // src: client.dll:0x18d440
DEFINE_HUD_SELF_EVENT_REGISTRAR(DropDownSelectionChanged) // src: client.dll:0x18dad0
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACToggleFlipBoard)       // src: client.dll:0x18e060
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACFinishEndGame)         // src: client.dll:0x18e1f0
DEFINE_HUD_SELF_EVENT_REGISTRAR(StyleClassesChanged)      // src: client.dll:0x18e300
DEFINE_HUD_SELF_EVENT_REGISTRAR(DACUpdateShopGold)        // src: client.dll:0x18e5b0

// src: client.dll:0x150478..0x150c42 (CDAC_UI_Hud constructor registers all 16 self-panel event handlers)
void RegisterHudSelfEvents(CDAC_UI_Hud* pHud, const HudSelfEventHandlerFn& pfn) {
    RegisterHudEvent_DACShowHudZoo(g_Event_DACShowHudZoo, pHud, pfn);
    RegisterHudEvent_DACHideHudZoo(g_Event_DACHideHudZoo, pHud, pfn);
    RegisterHudEvent_DACIntroStarted(g_Event_DACIntroStarted, pHud, pfn);
    RegisterHudEvent_DACIntroFinished(g_Event_DACIntroFinished, pHud, pfn);
    RegisterHudEvent_DACShowMenuButtons(g_Event_DACShowMenuButtons, pHud, pfn);
    RegisterHudEvent_DACToggleMenuButtons(g_Event_DACToggleMenuButtons, pHud, pfn);
    RegisterHudEvent_DACHideMenuButtons(g_Event_DACHideMenuButtons, pHud, pfn);
    RegisterHudEvent_DACReturnToDashboard(g_Event_DACReturnToDashboard, pHud, pfn);
    RegisterHudEvent_DACShowHeropediaPopup(g_Event_DACShowHeropediaPopup, pHud, pfn);
    RegisterHudEvent_DACShowSynergyHighlight(g_Event_DACShowSynergyHighlight, pHud, pfn);
    RegisterHudEvent_DACShowLeaderboardTab(g_Event_DACShowLeaderboardTab, pHud, pfn);
    RegisterHudEvent_DropDownSelectionChanged(g_Event_DropDownSelectionChanged, pHud, pfn);
    RegisterHudEvent_DACToggleFlipBoard(g_Event_DACToggleFlipBoard, pHud, pfn);
    RegisterHudEvent_DACFinishEndGame(g_Event_DACFinishEndGame, pHud, pfn);
    RegisterHudEvent_StyleClassesChanged(g_Event_StyleClassesChanged, pHud, pfn);
    RegisterHudEvent_DACUpdateShopGold(g_Event_DACUpdateShopGold, pHud, pfn);
}
