// src: RTTI .?AVCDAC_UI_Hud@@ (client.dll:0x14e700) + str event names from
//      work/src/client.dll/0x001890_dyninit_event_registration_instances.cpp
// Reconstructed Panorama unhandled-event handler registrars (34 x 113 B, client.dll:0x18cba0..0x18e640).
// Built with /GL LTCG: Caller passes each global CPanoramaSymbol so MSVC /GL constant-propagates the
// symbol into each registrar while keeping the unused parameter home slot reused for the by-value copy.
// Area game: --profile valve --toolset 14.29.30148 -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"

// Identity pointer adjustment helper shared across client.dll delegate makers (mov rax, rcx; ret).
extern void* GetEventDelegateTarget(void* pObj); // src: client.dll:0x074420

// Authentic event symbol globals (src: str in 0x001890_dyninit_event_registration_instances.cpp).
extern panorama::CPanoramaSymbol g_Event_DACToggleScoreboard;                 // src: client.dll:0x10a8f7c
extern panorama::CPanoramaSymbol g_Event_DACShowBattlePassProgress;           // src: client.dll:0x10a8d78
extern panorama::CPanoramaSymbol g_Event_DACHideBattlePassProgress;           // src: client.dll:0x10a8d7c
extern panorama::CPanoramaSymbol g_Event_DACSelectedPlayerLeveledUp;          // src: client.dll:0x10a8cbc
extern panorama::CPanoramaSymbol g_Event_DACPuzzleIntroStarted;               // src: client.dll:0x10a8cd0
extern panorama::CPanoramaSymbol g_Event_DACPuzzleIntroFinished;              // src: client.dll:0x10a8cd4
extern panorama::CPanoramaSymbol g_Event_DACShowUnderlordTalentSelector;      // src: client.dll:0x10a8d24
extern panorama::CPanoramaSymbol g_Event_DACBoardClick;                       // src: client.dll:0x10a8d50
extern panorama::CPanoramaSymbol g_Event_DACShowPlayerStatePopup;             // src: client.dll:0x10a8cf4
extern panorama::CPanoramaSymbol g_Event_DACSpectatePlayer;                   // src: client.dll:0x10a8cf8
extern panorama::CPanoramaSymbol g_Event_DACReturnFromSpectating;             // src: client.dll:0x10a8cfc
extern panorama::CPanoramaSymbol g_Event_DACSpectatePlayerOpponent;           // src: client.dll:0x10a8d04
extern panorama::CPanoramaSymbol g_Event_DACSpectatePlayerAwayGame;           // src: client.dll:0x10a8d08
extern panorama::CPanoramaSymbol g_Event_DACSpectateTeammate;                 // src: client.dll:0x10a8d0c
extern panorama::CPanoramaSymbol g_Event_DACShopVisibilityChanged;            // src: client.dll:0x10a95d0
extern panorama::CPanoramaSymbol g_Event_DACForceMobileLayoutChanged;         // src: client.dll:0x10a8e98
extern panorama::CPanoramaSymbol g_Event_DACSettingsChanged;                  // src: client.dll:0x10a95d8
extern panorama::CPanoramaSymbol g_Event_DACResolutionChanged;                // src: client.dll:0x10a8f8c
extern panorama::CPanoramaSymbol g_Event_DACCreateParticle;                   // src: client.dll:0x10a8d44
extern panorama::CPanoramaSymbol g_Event_DACCreateParticle2;                  // src: client.dll:0x10a8d48
extern panorama::CPanoramaSymbol g_Event_DACHudPlaySoundEffect;               // src: client.dll:0x10a8fb0
extern panorama::CPanoramaSymbol g_Event_DACToggleGameStatePanel;             // src: client.dll:0x10a8d4c
extern panorama::CPanoramaSymbol g_Event_DACStartSendingBoardSpray;           // src: client.dll:0x10a8f08
extern panorama::CPanoramaSymbol g_Event_DACSendBoardSpray;                   // src: client.dll:0x10a8bb0
extern panorama::CPanoramaSymbol g_Event_DACSendPlayerChatLine;               // src: client.dll:0x10a8f04
extern panorama::CPanoramaSymbol g_Event_DACSendPlayerCustomChatLine;         // src: client.dll:0x10a8bac
extern panorama::CPanoramaSymbol g_Event_DACCreateDuosMessage;                // src: client.dll:0x10a8f0c
extern panorama::CPanoramaSymbol g_Event_DACPlayerReceivedUnitFromDuosPartner;// src: client.dll:0x10a8c7c
extern panorama::CPanoramaSymbol g_Event_DACMatchWaitingForPlayers;           // src: client.dll:0x10a8d5c
extern panorama::CPanoramaSymbol g_Event_DACRemoveClass;                      // src: client.dll:0x10a8d60
extern panorama::CPanoramaSymbol g_Event_DACIndividualPostMatchStatsReceived; // src: client.dll:0x10a8d88
extern panorama::CPanoramaSymbol g_Event_DACGameModeStateReceived;            // src: client.dll:0x10a8d90
extern panorama::CPanoramaSymbol g_Event_DACDisplayErrorMessage;              // src: client.dll:0x10a8d94
extern panorama::CPanoramaSymbol g_Event_DACPuzzleNewBestScore;               // src: client.dll:0x10a8d9c

struct HudMfpRaw {
    void* m_pfn;
    int32_t m_nAdj;
    int32_t m_nPad;
};

using HudEventHandlerFn = bool (CDAC_UI_Hud::*)();

static inline panorama::CUtlAbstractDelegate MakeHudDelegate(CDAC_UI_Hud* pHud, const HudEventHandlerFn& pfn) {
    union { HudEventHandlerFn f; HudMfpRaw r; } u;
    u.f = pfn;
    void* pTarget = GetEventDelegateTarget(reinterpret_cast<char*>(pHud) + u.r.m_nAdj);
    u.f = pfn;
    return panorama::CUtlAbstractDelegate(pTarget, u.r.m_pfn);
}

#define DEFINE_HUD_UNHANDLED_REGISTRAR(EventName) \
    void RegisterUnhandled_##EventName(const panorama::CPanoramaSymbol& sym, CDAC_UI_Hud* pHud, const HudEventHandlerFn& pfn) { \
        panorama::IUIEngine* pEngine = g_pUIEngine; \
        if (pEngine) { \
            pEngine->RegisterForUnhandledEvent(sym, MakeHudDelegate(pHud, pfn)); \
        } \
    }

DEFINE_HUD_UNHANDLED_REGISTRAR(DACToggleScoreboard)                  // src: client.dll:0x18cba0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACShowBattlePassProgress)            // src: client.dll:0x18cc20
DEFINE_HUD_UNHANDLED_REGISTRAR(DACHideBattlePassProgress)            // src: client.dll:0x18cca0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSelectedPlayerLeveledUp)           // src: client.dll:0x18cd20
DEFINE_HUD_UNHANDLED_REGISTRAR(DACPuzzleIntroStarted)                // src: client.dll:0x18cda0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACPuzzleIntroFinished)               // src: client.dll:0x18ce20
DEFINE_HUD_UNHANDLED_REGISTRAR(DACShowUnderlordTalentSelector)       // src: client.dll:0x18d4d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACBoardClick)                        // src: client.dll:0x18d550
DEFINE_HUD_UNHANDLED_REGISTRAR(DACShowPlayerStatePopup)              // src: client.dll:0x18d5d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSpectatePlayer)                    // src: client.dll:0x18d650
DEFINE_HUD_UNHANDLED_REGISTRAR(DACReturnFromSpectating)              // src: client.dll:0x18d6d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSpectatePlayerOpponent)            // src: client.dll:0x18d750
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSpectatePlayerAwayGame)            // src: client.dll:0x18d7d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSpectateTeammate)                  // src: client.dll:0x18d850
DEFINE_HUD_UNHANDLED_REGISTRAR(DACShopVisibilityChanged)             // src: client.dll:0x18d8d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACForceMobileLayoutChanged)          // src: client.dll:0x18d950
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSettingsChanged)                   // src: client.dll:0x18d9d0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACResolutionChanged)                 // src: client.dll:0x18da50
DEFINE_HUD_UNHANDLED_REGISTRAR(DACCreateParticle)                    // src: client.dll:0x18db60
DEFINE_HUD_UNHANDLED_REGISTRAR(DACCreateParticle2)                   // src: client.dll:0x18dbe0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACHudPlaySoundEffect)                // src: client.dll:0x18dc60
DEFINE_HUD_UNHANDLED_REGISTRAR(DACToggleGameStatePanel)              // src: client.dll:0x18dce0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACStartSendingBoardSpray)            // src: client.dll:0x18dd60
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSendBoardSpray)                    // src: client.dll:0x18dde0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSendPlayerChatLine)                // src: client.dll:0x18de60
DEFINE_HUD_UNHANDLED_REGISTRAR(DACSendPlayerCustomChatLine)          // src: client.dll:0x18dee0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACCreateDuosMessage)                 // src: client.dll:0x18df60
DEFINE_HUD_UNHANDLED_REGISTRAR(DACPlayerReceivedUnitFromDuosPartner) // src: client.dll:0x18dfe0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACMatchWaitingForPlayers)            // src: client.dll:0x18e0f0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACRemoveClass)                       // src: client.dll:0x18e170
DEFINE_HUD_UNHANDLED_REGISTRAR(DACIndividualPostMatchStatsReceived)  // src: client.dll:0x18e280
DEFINE_HUD_UNHANDLED_REGISTRAR(DACGameModeStateReceived)             // src: client.dll:0x18e4b0
DEFINE_HUD_UNHANDLED_REGISTRAR(DACDisplayErrorMessage)               // src: client.dll:0x18e530
DEFINE_HUD_UNHANDLED_REGISTRAR(DACPuzzleNewBestScore)                // src: client.dll:0x18e640

// src: client.dll:0x14e700 (CDAC_UI_Hud ctor registers all 34 unhandled events below)
void RegisterHudUnhandledEvents_Batch17(CDAC_UI_Hud* pHud, const HudEventHandlerFn& pfn) {
    RegisterUnhandled_DACToggleScoreboard(g_Event_DACToggleScoreboard, pHud, pfn);
    RegisterUnhandled_DACShowBattlePassProgress(g_Event_DACShowBattlePassProgress, pHud, pfn);
    RegisterUnhandled_DACHideBattlePassProgress(g_Event_DACHideBattlePassProgress, pHud, pfn);
    RegisterUnhandled_DACSelectedPlayerLeveledUp(g_Event_DACSelectedPlayerLeveledUp, pHud, pfn);
    RegisterUnhandled_DACPuzzleIntroStarted(g_Event_DACPuzzleIntroStarted, pHud, pfn);
    RegisterUnhandled_DACPuzzleIntroFinished(g_Event_DACPuzzleIntroFinished, pHud, pfn);
    RegisterUnhandled_DACShowUnderlordTalentSelector(g_Event_DACShowUnderlordTalentSelector, pHud, pfn);
    RegisterUnhandled_DACBoardClick(g_Event_DACBoardClick, pHud, pfn);
    RegisterUnhandled_DACShowPlayerStatePopup(g_Event_DACShowPlayerStatePopup, pHud, pfn);
    RegisterUnhandled_DACSpectatePlayer(g_Event_DACSpectatePlayer, pHud, pfn);
    RegisterUnhandled_DACReturnFromSpectating(g_Event_DACReturnFromSpectating, pHud, pfn);
    RegisterUnhandled_DACSpectatePlayerOpponent(g_Event_DACSpectatePlayerOpponent, pHud, pfn);
    RegisterUnhandled_DACSpectatePlayerAwayGame(g_Event_DACSpectatePlayerAwayGame, pHud, pfn);
    RegisterUnhandled_DACSpectateTeammate(g_Event_DACSpectateTeammate, pHud, pfn);
    RegisterUnhandled_DACShopVisibilityChanged(g_Event_DACShopVisibilityChanged, pHud, pfn);
    RegisterUnhandled_DACForceMobileLayoutChanged(g_Event_DACForceMobileLayoutChanged, pHud, pfn);
    RegisterUnhandled_DACSettingsChanged(g_Event_DACSettingsChanged, pHud, pfn);
    RegisterUnhandled_DACResolutionChanged(g_Event_DACResolutionChanged, pHud, pfn);
    RegisterUnhandled_DACCreateParticle(g_Event_DACCreateParticle, pHud, pfn);
    RegisterUnhandled_DACCreateParticle2(g_Event_DACCreateParticle2, pHud, pfn);
    RegisterUnhandled_DACHudPlaySoundEffect(g_Event_DACHudPlaySoundEffect, pHud, pfn);
    RegisterUnhandled_DACToggleGameStatePanel(g_Event_DACToggleGameStatePanel, pHud, pfn);
    RegisterUnhandled_DACStartSendingBoardSpray(g_Event_DACStartSendingBoardSpray, pHud, pfn);
    RegisterUnhandled_DACSendBoardSpray(g_Event_DACSendBoardSpray, pHud, pfn);
    RegisterUnhandled_DACSendPlayerChatLine(g_Event_DACSendPlayerChatLine, pHud, pfn);
    RegisterUnhandled_DACSendPlayerCustomChatLine(g_Event_DACSendPlayerCustomChatLine, pHud, pfn);
    RegisterUnhandled_DACCreateDuosMessage(g_Event_DACCreateDuosMessage, pHud, pfn);
    RegisterUnhandled_DACPlayerReceivedUnitFromDuosPartner(g_Event_DACPlayerReceivedUnitFromDuosPartner, pHud, pfn);
    RegisterUnhandled_DACMatchWaitingForPlayers(g_Event_DACMatchWaitingForPlayers, pHud, pfn);
    RegisterUnhandled_DACRemoveClass(g_Event_DACRemoveClass, pHud, pfn);
    RegisterUnhandled_DACIndividualPostMatchStatsReceived(g_Event_DACIndividualPostMatchStatsReceived, pHud, pfn);
    RegisterUnhandled_DACGameModeStateReceived(g_Event_DACGameModeStateReceived, pHud, pfn);
    RegisterUnhandled_DACDisplayErrorMessage(g_Event_DACDisplayErrorMessage, pHud, pfn);
    RegisterUnhandled_DACPuzzleNewBestScore(g_Event_DACPuzzleNewBestScore, pHud, pfn);
}
