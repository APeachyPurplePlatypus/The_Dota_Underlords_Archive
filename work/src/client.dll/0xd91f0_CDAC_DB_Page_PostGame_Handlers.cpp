// src: RTTI .?AVCDAC_DB_Page_PostGame@@ (handlers registered by the constructor client.dll:0xd7da0); str "ScoreboardPage",
//      "SeasonProgressPage", "Page"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_postgame.h"
#include "source2/client_net_stats.h"
#include "source2/panorama_event.h"

class DACSwitchToGame {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f84
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xd91f0
bool CDAC_DB_Page_PostGame::OnClientConnectionStateChanged() {
    if (m_pPanel->HasClass("ScoreboardPage")) {
        m_bScoreboardShown = true;
        m_pPanel->SwitchClass("Page", "SeasonProgressPage");
    } else {
        OnShowScoreboard();
    }
    return true;
}

// client.dll:0xdbe50
bool CDAC_DB_Page_PostGame::OnReturnToGame() {
    if (GetDACClientNetStats()->m_nConnectionState == k_nConnectionStateInGame)
        panorama::UIEngine()->DispatchEvent(DACSwitchToGame::MakeEvent(nullptr));
    return true;
}
