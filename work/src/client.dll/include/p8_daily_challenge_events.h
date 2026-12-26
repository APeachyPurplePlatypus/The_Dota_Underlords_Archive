#pragma once
#include "p8_dac_ui_panels.h"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/panorama/panel_children.h"

namespace panorama {
inline void RegisterDailyChallengeUpdates(CPanel2D* container) {
    for (auto* challenge : PanelChildren<CDAC_UI_DailyChallenge>{container}) {
        if (challenge)
            RegisterForUnhandledEvent(g_Event_DACPrivatePlayerStateUpdated, challenge,
                                      &CDAC_UI_DailyChallenge::OnPrivatePlayerStateUpdated);
    }
}
} // namespace panorama
