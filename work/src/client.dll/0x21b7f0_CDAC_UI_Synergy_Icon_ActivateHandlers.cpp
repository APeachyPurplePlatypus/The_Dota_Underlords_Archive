// src: RTTI .?AVCDAC_UI_Synergy_Icon@@, .?AVCDAC_UI_Synergy_Icon_NoBars@@; event "DACSynergyIconActivate", registered by the
//      constructors client.dll:0x21ab80 and 0x21b920
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gamemessages.pb.h"
#include "include/p8_dac_ui_panels.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_panorama_uievent_factories.h"
#include "source2/tier1/configvalue.h"

extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78 (0 = touch, 1 = cursor)

// client.dll:0x21b7f0 (149 B)
bool CDAC_UI_Synergy_Icon::OnActivate() {
    if (g_pDACUIHud && g_pDACUIHud->IsDuosMessageWaitingForTarget()) {
        g_pDACUIHud->SendDuosSynergyMessage(m_eKeyword);
        return true;
    }
    if (dac_ui_input_mode.Get() == 0)
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACShowSynergyPopup(this, m_eKeyword, m_PlayerSlot));
    return true;
}

// client.dll:0x21bb40 (149 B)
bool CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconActivate() {
    if (g_pDACUIHud && g_pDACUIHud->IsDuosMessageWaitingForTarget()) {
        g_pDACUIHud->SendDuosSynergyMessage(m_eKeyword);
        return true;
    }
    if (dac_ui_input_mode.Get() == 0)
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACShowSynergyPopup(this, m_eKeyword, m_PlayerSlot));
    return true;
}
