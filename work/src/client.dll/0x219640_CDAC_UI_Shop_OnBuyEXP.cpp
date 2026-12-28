// src: RTTI .?AVCDAC_UI_Shop@@ (handler registered by its constructor client.dll:0x211b00); str "#DAC_ErrorMsg_CannotAffordXP",
//      "DAC_UI.Shop_HeroBuy_CannotAfford", "DAC_TUT.Crow_MeepMop", "PressButtonAnim"
#define CLIENT_DLL
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_shop.h"
#include "source2/dac_client_player_states.h"
#include "source2/dac_game_constants.h"
#include "source2/panorama_event_parse.h"
#include "source2/panorama/iuisoundsystem.h"

// src: 0x13b680_DACDisplayErrorMessage_MakeEvent.cpp (the same event, expanded here)
class DACDisplayErrorMessage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d94

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0) {
        return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x219640 (458 B)
bool CDAC_UI_Shop::OnBuyEXP() {
    if (GetLocalPlayerState()->gold() < CDACGameConstants::Get()->m_nExperiencePurchaseGoldCost) {
        panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_UI.Shop_HeroBuy_CannotAfford", 2, 1.0f, 0.5f, 1.0f);
        panorama::UIEngine()->DispatchEvent(DACDisplayErrorMessage::MakeEvent(nullptr, "#DAC_ErrorMsg_CannotAffordXP"));
    }
    UpdatePlayerXP();
    UpdateLevelUpState();
    if (CDACGameConstants::Get()->m_nExperiencePurchaseGoldCost == 0) {
        panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_TUT.Crow_MeepMop", 2, 1.0f, 0.5f, 1.0f);
        return true;
    }
    m_pLevelUpButton->m_pPanel->RemoveClass("PressButtonAnim");
    m_pLevelUpButton->m_pPanel->ApplyStyles(false);
    m_pLevelUpButton->m_pPanel->AddClass("PressButtonAnim");
    return true;
}
