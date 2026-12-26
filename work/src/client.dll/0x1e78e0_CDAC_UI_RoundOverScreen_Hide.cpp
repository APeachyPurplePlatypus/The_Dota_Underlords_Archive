// src: RTTI .?AVCDAC_UI_RoundOverScreen@@ (handler registered by the constructor client.dll:0x1e6b60);
//      str "ShowHealthLost", "AnimateIn", "AnimateOut", "ShowFightResult", "ShowVictory", "ShowDefeat", "ShowDraw"
#include "source2/client_ui_round_over_screen.h"
#include "source2/tier1/utlvector.h"

// guess: name and meaning (ids of the screens that hold back the game; the round-over screen removes its own, 1)
extern CUtlVector<int> g_vecActiveOverlayScreens; // src: client.dll:0x1158fd0

// client.dll:0x1e78e0
bool CDAC_UI_RoundOverScreen::OnRoundOverHidden() {
    m_pPanel->RemoveClass("ShowHealthLost");
    m_pPanel->RemoveClass("AnimateIn");
    m_pPanel->RemoveClass("AnimateOut");
    m_pPanel->RemoveClass("ShowFightResult");
    m_pPanel->RemoveClass("ShowVictory");
    m_pPanel->RemoveClass("ShowDefeat");
    m_pPanel->RemoveClass("ShowDraw");
    m_pPanel->RemoveClass("DamageApplied");
    m_pPanel->RemoveClass("Visible");
    m_pPanel->ApplyStyles(false);
    g_vecActiveOverlayScreens.FindAndRemove(1);
    return true;
}
