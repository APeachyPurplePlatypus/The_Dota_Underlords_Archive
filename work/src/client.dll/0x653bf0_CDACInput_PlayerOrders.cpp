// src: RTTI .?AVCDACInput@@, .?AVCMsgPlayerOrder@@; str "sv_cheats"
// The generated constructors are expanded across files, so the source is linked with the whole generated file:
// --protobuf-obj dac_gamemessages (matching New() of CMsgPlayerOrder: client.dll 0x363010, 0x3719e0, server.dll 0x485e40, 0x4933e0)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_entities.h"
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_input.h"
#include "source2/client_game_message_handlers.h"
#include "source2/tier1/utlstring.h"
#include "source2/dac_client_player_lookup.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"
#include "source2/panorama/iuiengine.h"

#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_panel_state_handlers.h"

// client.dll:0x653bf0
void CDACInput::StepForward() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_StepForward);
    SendPlayerOrder(msg, false);
}

// client.dll:0x653d60
void CDACInput::PauseGame() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_PauseGame);
    SendPlayerOrder(msg, false);
}

// client.dll:0x653ed0
void CDACInput::ResumeGame() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_ResumeGame);
    SendPlayerOrder(msg, false);
}

// src: guess - one-parameter order expanded at client.dll:0x15e8fc. Zero leaves param1 absent.
static inline void SendSingleParamOrder(CDACInput& input, EPlayerOrder eOrder, bool bAllowSpoof, int32_t nParam1) {
    CMsgPlayerOrder msg;
    msg.set_order(eOrder);
    if (nParam1)
        msg.set_param1(nParam1);
    input.SendPlayerOrder(msg, bAllowSpoof);
}

// client.dll:0x654ab0
void CDACInput::SendPlayerOrder(EPlayerOrder eOrder, bool bAllowSpoof, int32_t nUnused, int32_t nParam1, int32_t nParam2, int32_t nParam3,
                                int32_t nParam4, int32_t nParam5, int32_t nParam6) {
    CMsgPlayerOrder msg;
    msg.set_order(eOrder);
    if (nParam1)
        msg.set_param1(nParam1);
    if (nParam2)
        msg.set_param2(nParam2);
    if (nParam3)
        msg.set_param3(nParam3);
    if (nParam4)
        msg.set_param4(nParam4);
    if (nParam5)
        msg.set_param5(nParam5);
    SendPlayerOrder(msg, bAllowSpoof);
}

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9
extern panorama::CPanoramaSymbol g_symDACCloseShop; // src: client.dll:0x10a95cc

// src: guess - convert the registered event symbol to its Panorama event type.
static CUIEventType EventTypeFromSymbol(panorama::CPanoramaSymbol symbol) {
    CUIEventType type;
    type.m_nValue = symbol.m_nId;
    return type;
}

// src: guess - DACCloseShop factory (client.dll:0x1489c0), expanded for an untargeted event.
static inline panorama::IUIEvent* CreateUIEvent_DACCloseShop(panorama::IUIPanelClient* target) {
    return new panorama::CUIEvent0(EventTypeFromSymbol(g_symDACCloseShop), target ? target->UIPanel() : nullptr);
}

// src: str "SpectateTransition", event "DACSpectatePlayer" (client.dll:0x15e810)
bool CDAC_UI_Hud::SpectatePlayer(PlayerSlot_t slot) {
    const CMsgPublicPlayerState* player = FindPublicPlayerState(slot);
    if (!player || player->health() <= 0 || slot == g_LocalPlayerSlot)
        return true;

    m_pPanel->AddClass("SpectateTransition");
    constexpr float transitionSeconds = 0.1f;
    m_flSpectateTransitionEndTime = ReadClientCurTime() + transitionSeconds;
    m_flSpectateTransitionDuration = transitionSeconds;

    SendSingleParamOrder(g_DACInput, EPlayerOrder_SpectatePlayer, false, slot.m_nSlot);
    g_DACClientSimulation.SetSelectedPlayerSlot(slot);

    panorama::IUIEngine* engine = g_pUIEngine;
    engine->DispatchEvent(CreateUIEvent_DACCloseShop(nullptr));
    return true;
}

// src: RTTI CDAC_UI_ItemSelect, event "DACItemMulligan" registered at client.dll:0x16df5f.
bool CDAC_UI_ItemSelect::OnItemMulligan() {
    if (m_bChoicesAccepted && g_DACClientSimulation.IsLocalPlayerAlive() && GetLocalPlayerSlot().m_nSlot) {
        CMsgPlayerOrder order;
        order.set_order(EPlayerOrder_ItemRewardChoiceReroll);
        g_DACInput.SendPlayerOrder(order, true);
    }
    return true;
}
