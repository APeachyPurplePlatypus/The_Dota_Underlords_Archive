// src: RTTI .?AVCDAC_UI_RoundOverScreen@@ (handler registered by the constructor client.dll:0x1e6b60, 0x1e6df6);
//      str "GameModeDuos", "DuosTeam_%d", "TeamName", "dac_round_over_enabled"
#define CLIENT_DLL
#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "0x1545c0_CDAC_UI_Hud_UpdateDebugTalentOptions.cpp" // group member client.dll:0x1545c0
#include "source2/dac_client_player_lookup.h"
#include "source2/client_ui_round_over_screen.h"
#include "source2/panorama_event.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"

extern ConVar dac_round_over_enabled; // src: client.dll:0x114c020

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowRoundOverScreen {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8ba8
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd); // src: client.dll:0x139820
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, PlayerSlot_t a1) { // src: client.dll:0x139720
        return new panorama::CUIEvent2<int, PlayerSlot_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// guess: name
static inline PlayerSlot_t ToPlayerSlot(uint32_t nSlot) {
    PlayerSlot_t playerSlot;
    playerSlot.m_nSlot = nSlot;
    return playerSlot;
}

// client.dll:0x1e7610
bool CDAC_UI_RoundOverScreen::OnPlayerCombatResult(PlayerSlot_t nPlayerSlot, const CMsgPlayerCombatResult& msgResult) {
    if (!(nPlayerSlot == GetLocalPlayerSlot()))
        return false;
    if (!dac_round_over_enabled.GetBool() || g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Sandbox)
        return true;

    m_CombatResult.CopyFrom(msgResult);
    if (!msgResult.has_opponent_player_slot())
        return true;

    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Duos) {
        m_pPanel->SwitchClass("GameMode", "GameModeDuos");
        m_nVictoryLevel = msgResult.victory_level();
        const CMsgPublicPlayerState* pPlayerState = GetLocalPlayerState();
        SwitchClass("TeamName", CFmtStr("DuosTeam_%d", pPlayerState->lobby_team() + 1));
    } else {
        SetupDefaultRoundOver(msgResult);
    }
    m_pPanel->ApplyStyles(true);

    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACShowRoundOverScreen::MakeEvent(nullptr, 0, ToPlayerSlot(msgResult.opponent_player_slot())));
    return true;
}

// The registration of the event type (declarations as in 0x001890_dyninit_event_registration_instances.cpp).
struct CSignature;
extern CSignature* FUN_139930(CSignature* pThis, void* pExtra); // src: client.dll:0x139930
extern void FUN_af5a50(CUIEventType* pEventType, const char* pszName, int nParams, bool bPanelEvent, void (*pfnParse)(), void (*pfnSignature)(),
                       void (*pfn3)(), void (*pfn4)(), void (*pfn5)(), const char* pszA, const char* pszB, bool bLast); // src: client.dll:0xaf5a50
extern const char g_sz_d08df0[]; // src: client.dll:0xd08df0

// client.dll:0x00cfa0
namespace {
struct Init_00cfa0 {
    Init_00cfa0() {
        FUN_af5a50(&DACShowRoundOverScreen::s_EventType, "DACShowRoundOverScreen", 2, false,
                   (void (*)())DACShowRoundOverScreen::CreateEventFromString, (void (*)())FUN_139930, 0, 0, 0, g_sz_d08df0, g_sz_d08df0, false);
    }
} g_Init_00cfa0;
}
