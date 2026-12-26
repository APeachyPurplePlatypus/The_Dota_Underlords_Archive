// src: RTTI .?AVCUI_TooltipManager@@ (client.dll). Handler registered by the constructor client.dll:0x946610. Area game.
// One show handler per source file: the shared tail CUI_TooltipManager::ShowTooltip (out of line at client.dll:0x946a80)
// is expanded in every shipped show handler, which the compiler only does for a single call site in the translation unit.
// Game code allocates panels with the tier0 inline operator new (see panorama/panel2d.h).
#define PANORAMA_GAME_INLINE_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x946e10; event "UIShowTitleTextTooltipStyled"
bool CUI_TooltipManager::OnShowTitleTextTooltipStyled(const CPanelPtr<IUIPanel>& hTarget, const char* pchTitle, const char* pchText, const char* pchClass) {
    if (!BCanShowTooltip(hTarget))
        return false;
    IUIPanel* pPanel = m_pPanel->FindChild("TitleTextTooltip");
    CUI_Tooltip_TitleText* pTooltip = pPanel ? static_cast<CUI_Tooltip_TitleText*>(pPanel->ClientPtr()) : nullptr;
    if (!pTooltip)
        pTooltip = new CUI_Tooltip_TitleText(this, "TitleTextTooltip");
    pTooltip->m_hTargetPanel = hTarget.m_Handle;
    pTooltip->m_pTitleLabel->SetTextWithType(pchTitle, 0);
    pTooltip->m_pTextLabel->SetTextWithType(pchText, 0);
    pTooltip->m_pPanel->SwitchClass("tooltip_class", pchClass);
    return ShowTooltip("TitleTextTooltip", hTarget);
}
