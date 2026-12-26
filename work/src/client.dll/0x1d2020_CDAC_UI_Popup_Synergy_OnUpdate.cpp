// src: RTTI .?AVCDAC_UI_Popup_Synergy@@ (handler registered at client.dll:0x1d1f19); dynamic_cast to
//      .?AVCDAC_UI_Synergy_Icon_NoBars@@ and .?AVCDAC_UI_Synergy_Icon@@
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "include/p8_dac_ui_panels.h"
#include "source2/client_ui_popup_synergy.h"
#include "source2/panorama/iuipanelstyle.h"

#include <math.h>

const float k_flMinTargetOpacity = 0.1f;   // guess: name
const float k_flMaxTargetMovement = 1.0f;  // guess: name

static inline float GetPanelOpacity(panorama::CPanel2D* pPanel) { // guess: name
    float flOpacity;
    pPanel->m_pPanel->AccessIUIStyle()->GetOpacity(&flOpacity);
    return flOpacity;
}

// client.dll:0x1d2020
bool CDAC_UI_Popup_Synergy::OnUpdate() {
    panorama::CPanel2D* pTarget = m_hTargetPanel.Get();
    if (pTarget && pTarget->m_pPanel->IsVisible()) {
        if (GetPanelOpacity(pTarget) >= k_flMinTargetOpacity) {
            CDAC_UI_Synergy_Icon_NoBars* pIconNoBars = dynamic_cast<CDAC_UI_Synergy_Icon_NoBars*>(pTarget);
            if (!pIconNoBars || pIconNoBars->m_eKeyword == m_nKeyword) {
                CDAC_UI_Synergy_Icon* pIcon = dynamic_cast<CDAC_UI_Synergy_Icon*>(pTarget);
                if (!pIcon || pIcon->m_eKeyword == m_nKeyword) {
                    float flX, flY;
                    pTarget->GetPositionWithinWindow(&flX, &flY);
                    if (fabsf(m_flTargetX - flX) + fabsf(m_flTargetY - flY) <= k_flMaxTargetMovement)
                        return true;
                }
            }
        }
    }
    Close();
    return true;
}
