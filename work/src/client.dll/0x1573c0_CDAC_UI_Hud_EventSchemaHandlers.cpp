// src: RTTI CDAC_UI_Hud; str "DACShowBattlePassProgress", "DACShowMenuButtons", "HasEventData",
//      "HUD_BattlePassProgressVisible", "MenuButtonsVisible"
#include "include/w181_dac_event_schema.h"
#include "../../include/source2/client_panorama_social_hud_handlers.h"

// src: RTTI CDACInput (vtable client.dll:0xe2e5c8 stored at 0x1158aa0 by the static constructor 0x64e720)
class CDACInput {
public:
    // guess: name; switches the input mode kept at +0x210 and posts the matching UI events
    void SetInputMode(int nMode, bool bOnlyIfChanged); // src: client.dll:0x64f1a0
};
extern CDACInput g_DACInput; // src: client.dll:0x1158aa0 // guess: name

bool CDAC_UI_Hud::OnShowBattlePassProgress()
{
    bool bHasEventData = CDACEventSchema::GetActiveSchema()->HasEventData();
    m_pPanel->SetHasClass("HasEventData", bHasEventData);
    m_pPanel->SetHasClass("HUD_BattlePassProgressVisible", true);
    return true;
}

bool CDAC_UI_Hud::OnShowMenuButtons()
{
    m_pPanel->AddClass("MenuButtonsVisible");
    g_DACInput.SetInputMode(1, true);
    bool bHasEventData = CDACEventSchema::GetActiveSchema()->HasEventData();
    m_pPanel->SetHasClass("HasEventData", bHasEventData);
    return true;
}
