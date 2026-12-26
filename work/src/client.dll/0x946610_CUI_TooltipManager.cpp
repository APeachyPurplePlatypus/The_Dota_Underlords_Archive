// src: RTTI .?AVCUI_TooltipManager@@ (client.dll): constructor (vtable client.dll:0xebaad8).
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x946610
CUI_TooltipManager::CUI_TooltipManager(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_bHasTargetPosition(false), m_flTargetX(0.0f), m_flTargetY(0.0f)
{
    RegisterForUnhandledEvent(g_Event_UIShowTextTooltip, this, &CUI_TooltipManager::OnShowTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTextTooltipStyled, this, &CUI_TooltipManager::OnShowTextTooltipStyled);
    RegisterForUnhandledEvent(g_Event_UIHideTextTooltip, this, &CUI_TooltipManager::OnHideTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTitleTextTooltip, this, &CUI_TooltipManager::OnShowTitleTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTitleTextTooltipStyled, this, &CUI_TooltipManager::OnShowTitleTextTooltipStyled);
    RegisterForUnhandledEvent(g_Event_UIHideTitleTextTooltip, this, &CUI_TooltipManager::OnHideTitleTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTitleImageTextTooltip, this, &CUI_TooltipManager::OnShowTitleImageTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTitleImageTextTooltipStyled, this, &CUI_TooltipManager::OnShowTitleImageTextTooltipStyled);
    RegisterForUnhandledEvent(g_Event_UIHideTitleImageTextTooltip, this, &CUI_TooltipManager::OnHideTitleImageTextTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowCustomLayoutParametersTooltip, this, &CUI_TooltipManager::OnShowCustomLayoutParametersTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowCustomLayoutTooltip, this, &CUI_TooltipManager::OnShowCustomLayoutTooltip);
    RegisterForUnhandledEvent(g_Event_UIHideCustomLayoutTooltip, this, &CUI_TooltipManager::OnHideCustomLayoutTooltip);
    RegisterForUnhandledEvent(g_Event_UIShowTooltipAtPos, this, &CUI_TooltipManager::OnShowTooltipAtPos);
}
