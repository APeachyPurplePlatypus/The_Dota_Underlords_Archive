// src: RTTI .?AVCDAC_UI_Synergy_Icon_NoBars@@ (client.dll): constructor;
//      str "file://{resources}/layout/dac_ui_synergy_icon_no_bars.xml".
// Link-time form: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps one symbol
// slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

using namespace panorama;

// client.dll:0x21b920
CDAC_UI_Synergy_Icon_NoBars::CDAC_UI_Synergy_Icon_NoBars(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_bTooltipEnabled(true)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_synergy_icon_no_bars.xml", false, false);
    RegisterEventHandler(g_Event_DACSynergyIconShowTooltip, this, this,
                         &CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconShowTooltip);
    RegisterEventHandler(g_Event_DACSynergyIconHideTooltip, this, this,
                         &CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconHideTooltip);
    RegisterEventHandler(g_Event_DACSynergyIconActivate, this, this,
                         &CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconActivate);
    m_pPanel->SetDisableFocusOnMouseDown(true);
}
