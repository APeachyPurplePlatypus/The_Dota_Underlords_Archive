// src: RTTI (.?AVCUI_TooltipManager@@, .?AVCDAC_UI_TooltipManager@@ in client.dll)
//      str ("sticky_tooltips", "DACTalentInfoTooltip", "DACSynergyTooltip",
//           "DACUnderlordAbilityTooltip", "DACMeterDetailsTooltip", "DACItemTooltip",
//           "DACPlayerTooltip", "DACXPTooltip", "DACHeroTooltip",
//           "TextTooltip", "TitleTextTooltip", "TitleImageTextTooltip")
//      client.dll:0x220200..0x220f80 (8) & 0x946dc0..0x947420 (3)
// Reconstructed Panorama UI tooltip manager hide handlers.

#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

bool CUI_TooltipManager::OnHideTextTooltip() {
    return HideTooltip("TextTooltip");
}

bool CUI_TooltipManager::OnHideTitleTextTooltip() {
    return HideTooltip("TitleTextTooltip");
}

bool CUI_TooltipManager::OnHideTitleImageTextTooltip() {
    return HideTooltip("TitleImageTextTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACTalentInfoTooltip() {
    return HideTooltip("DACTalentInfoTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACSynergyTooltip() {
    return HideTooltip("DACSynergyTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACUnderlordAbilityTooltip() {
    return HideTooltip("DACUnderlordAbilityTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACMeterDetailsTooltip() {
    return HideTooltip("DACMeterDetailsTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACItemTooltip() {
    return HideTooltip("DACItemTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACPlayerTooltip() {
    return HideTooltip("DACPlayerTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACXPTooltip() {
    return HideTooltip("DACXPTooltip");
}

bool CDAC_UI_TooltipManager::OnHideDACHeroTooltip() {
    return HideTooltip("DACHeroTooltip");
}
