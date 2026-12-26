// src: RTTI .?AVCDAC_UI_VSScreen@@ (client.dll): constructor; str "file://{resources}/layout/dac_ui_vs_screen.xml",
//      "NeutralRoundImage".
// Link-time form: this source is built alone with /GL and linked (work/toolchain/link_ltcg.sh); the plain compile of
// the same text shares one stack slot between the six registrations, the shipped code and the /GL build keep one
// symbol slot and one delegate slot per registration.  The factory 0x23aae0 calls this constructor out of line and
// is a separate source.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

using namespace panorama;

// client.dll:0x23ac70
CDAC_UI_VSScreen::CDAC_UI_VSScreen(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_bShowing(false), m_pNeutralRoundImage(nullptr)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_vs_screen.xml", false, false);
    RegisterEventHandler(g_Event_DACHideVSScreen, this, this, &CDAC_UI_VSScreen::OnHideVSScreen);
    RegisterEventHandler(g_Event_DACShowVSScreen, this, this, &CDAC_UI_VSScreen::OnShowVSScreen);
    RegisterForUnhandledEvent(g_Event_DACForceHideVSScreen, this, &CDAC_UI_VSScreen::OnHideVSScreen);
    RegisterForUnhandledEvent(g_Event_DACForceShowVSScreen, this, &CDAC_UI_VSScreen::OnShowVSScreen);
    RegisterForUnhandledEvent(g_Event_DACMatchStateChanged, this, &CDAC_UI_VSScreen::OnMatchStateChanged);
    RegisterForUnhandledEvent(g_Event_DACClosePopOvers, this, &CDAC_UI_VSScreen::OnClosePopOvers);
    IUIPanel* pNeutralRoundImage = m_pPanel->FindChildInLayoutFileRequired("NeutralRoundImage");
    m_pNeutralRoundImage = pNeutralRoundImage ? static_cast<CPanel2D*>(pNeutralRoundImage->ClientPtr()) : nullptr;
}
