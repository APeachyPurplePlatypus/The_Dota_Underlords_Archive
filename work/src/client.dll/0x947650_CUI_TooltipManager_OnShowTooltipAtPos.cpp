// src: RTTI .?AVCUI_TooltipManager@@ (client.dll): handler registered by the constructor client.dll:0x946610.
// Single-source link-time row (matches as a /GL link, not as a plain compile: the engine pointer is loaded before the
// three member stores).  Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x947650; event "UIShowTooltipAtPos": the show event it carries is dispatched while the target position is set
bool CUI_TooltipManager::OnShowTooltipAtPos(const CPanelPtr<IUIPanel>& hTarget, float flX, float flY, IUIEvent* pShowEvent) {
    m_flTargetX = flX;
    m_flTargetY = flY;
    m_bHasTargetPosition = true;
    UIEngine()->DispatchEvent(pShowEvent->Clone());
    m_bHasTargetPosition = false;
    return true;
}
