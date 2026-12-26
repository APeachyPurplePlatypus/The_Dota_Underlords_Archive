// src: RTTI .?AVCDAC_UI_Synergy_Icon@@ (client.dll): constructor; str "file://{resources}/layout/dac_ui_synergy_icon.xml".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"

using namespace panorama;

// client.dll:0x21ab80
CDAC_UI_Synergy_Icon::CDAC_UI_Synergy_Icon(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_nStyle(0), m_nSynergyLevel(0), m_nUnitCount(0), m_bShowBars(true),
      m_bTooltipEnabled(true), m_bHighlighted(false), m_nBarCount(0), m_nPlayerSlot(-1)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_synergy_icon.xml", false, false);
    RegisterEventHandler(g_Event_DACSynergyIconShowTooltip, this, this, &CDAC_UI_Synergy_Icon::OnShowTooltip);
    RegisterEventHandler(g_Event_DACSynergyIconHideTooltip, this, this, &CDAC_UI_Synergy_Icon::OnHideTooltip);
    RegisterEventHandler(g_Event_DACSynergyIconActivate, this, this, &CDAC_UI_Synergy_Icon::OnActivate);
    m_pPanel->SetDisableFocusOnMouseDown(true);
}
