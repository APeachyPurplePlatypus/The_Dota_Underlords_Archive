// src: RTTI .?AVCDAC_UI_UnderlordConfig@@ (client.dll): constructor; str "TabSelected".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_panorama_panel_state_handlers.h"

using namespace panorama;

// client.dll:0x229520
CDAC_UI_UnderlordConfig::CDAC_UI_UnderlordConfig(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_underlord_config.xml", false, false);
    panorama::IUIPanel* pTalentBrowser = m_pPanel->FindChildInLayoutFileRequired("TalentBrowser");
    m_pTalentBrowser = pTalentBrowser ? static_cast<CPanel2D*>(pTalentBrowser->ClientPtr()) : nullptr;
    RegisterEventHandler(g_Event_DACUnderlordActivate, this, this, &CDAC_UI_UnderlordConfig::OnUnderlordActivate);
    RegisterEventHandler(g_Event_DACUnderlordConfigBrowseTalents, this, this, &CDAC_UI_UnderlordConfig::OnUnderlordConfigBrowseTalents);
    RegisterEventHandler(g_Event_DACUnderlordPlayMonologue, this, this, &CDAC_UI_UnderlordConfig::OnUnderlordPlayMonologue);
    RegisterEventHandler(g_Event_DACUnderlordTabSelect, this, this, &CDAC_UI_UnderlordConfig::FUN_0022a4e0);
    RegisterEventHandler(g_Event_SwipedTo, this, this, &CDAC_UI_UnderlordConfig::OnSwipedTo);
    RegisterForUnhandledEvent(g_Event_DACEventUnderlordUpdated, this, &CDAC_UI_UnderlordConfig::OnUnderlordSelected);
    RegisterForUnhandledEvent(g_Event_DACEventDataUpdated, this, &CDAC_UI_UnderlordConfig::OnEventDataUpdated);
    m_pPanel->SwitchClass("TabSelected", "TabSelected0");
}
