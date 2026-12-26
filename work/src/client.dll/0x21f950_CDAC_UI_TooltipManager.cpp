// src: RTTI .?AVCDAC_UI_TooltipManager@@ (client.dll): constructor (vtable client.dll:0xd500b8).
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x21f950
CDAC_UI_TooltipManager::CDAC_UI_TooltipManager(CPanel2D* pParent, const char* pchPanelID)
    : CUI_TooltipManager(pParent, pchPanelID)
{
    RegisterForUnhandledEvent(g_Event_DACShowTalentInfoTooltip, this, &CDAC_UI_TooltipManager::OnShowDACTalentInfoTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideTalentInfoTooltip, this, &CDAC_UI_TooltipManager::OnHideDACTalentInfoTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowSynergyTooltip, this, &CDAC_UI_TooltipManager::OnShowDACSynergyTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideSynergyTooltip, this, &CDAC_UI_TooltipManager::OnHideDACSynergyTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowUnderlordAbilityTooltip, this, &CDAC_UI_TooltipManager::OnShowDACUnderlordAbilityTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideUnderlordAbilityTooltip, this, &CDAC_UI_TooltipManager::OnHideDACUnderlordAbilityTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowMeterDetailsTooltip, this, &CDAC_UI_TooltipManager::OnShowDACMeterDetailsTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideMeterDetailsTooltip, this, &CDAC_UI_TooltipManager::OnHideDACMeterDetailsTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowItemTooltip, this, &CDAC_UI_TooltipManager::OnShowDACItemTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowPrestigeItemTooltip, this, &CDAC_UI_TooltipManager::OnShowDACItemTooltipForEntity);
    RegisterForUnhandledEvent(g_Event_DACHideItemTooltip, this, &CDAC_UI_TooltipManager::OnHideDACItemTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowPlayerTooltip, this, &CDAC_UI_TooltipManager::OnShowDACPlayerTooltip);
    RegisterForUnhandledEvent(g_Event_DACHidePlayerTooltip, this, &CDAC_UI_TooltipManager::OnHideDACPlayerTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowXPTooltip, this, &CDAC_UI_TooltipManager::OnShowDACXPTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideXPTooltip, this, &CDAC_UI_TooltipManager::OnHideDACXPTooltip);
    RegisterForUnhandledEvent(g_Event_DACShowHeroTooltip, this, &CDAC_UI_TooltipManager::OnShowDACHeroTooltip);
    RegisterForUnhandledEvent(g_Event_DACHideHeroTooltip, this, &CDAC_UI_TooltipManager::OnHideDACHeroTooltip);
    GetMeterDetailsTooltip();
}
