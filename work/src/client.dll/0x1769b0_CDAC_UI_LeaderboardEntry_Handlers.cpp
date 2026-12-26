// src: RTTI .?AVCDAC_UI_LeaderboardEntry@@ (handlers registered by the constructor client.dll:0x1763d0); str "ShowChatMessage"
#include "source2/client_dac_match_state.h"
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/client_ui_panel_layouts.h"

// client.dll:0x13aa00
panorama::IUIEvent* CreateUIEvent_DACSetPlayerMuteStatus(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot, bool bMuted);

// client.dll:0x1769b0
bool CDAC_UI_LeaderboardEntry::OnMuteClicked() {
    m_pPanel->RemoveClass("ShowChatMessage");
    panorama::UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACSetPlayerMuteStatus(this, m_nEventPlayerSlot, true));
    return true;
}

// client.dll:0x177b00. When a new round starts, the entries show and hide their gold change one after the other.
bool CDAC_UI_LeaderboardEntry::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    if (change.m_New.m_eRoundPhase == 1 && change.m_New.m_ePhaseStep == 0 &&
        (change.m_Old.m_nRound != change.m_New.m_nRound || change.m_Old.m_eRoundPhase != 1 || change.m_Old.m_ePhaseStep != 0)) {
        panorama::CPanel2D* pLeaderboard = GetParentClient();
        int nPlace = pLeaderboard->m_pPanel->GetChildIndex(UIPanel());
        float flDelay = nPlace * 0.125f;
        if (!m_bField40 && nPlace >= 0 && m_nGoldDelta > 0)
            panorama::UIEngine()->DispatchEventAsync(flDelay, CreateUIEvent_DACShowLeaderboardGoldDelta(this, m_nEventPlayerSlot));
        panorama::UIEngine()->DispatchEventAsync(flDelay + 8.0f, CreateUIEvent_DACHideLeaderboardDeltas(this, m_nEventPlayerSlot));
    }
    return true;
}
