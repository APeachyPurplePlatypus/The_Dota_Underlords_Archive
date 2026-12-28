// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@; called by client.dll:0x0e1240 and 0x0e17d0
#include "source2/client_db_control_battlepass_reward_line.h"

// client.dll:0x0972c0 (282 B). Without the progress panel, the item that holds it is kept to show it there again.
void CDAC_DB_Control_BattlePass_RewardLine::SetShowProgressPanel(bool bShow) {
    m_bShowProgressPanel = bShow;
    if (!bShow) {
        panorama::CPanel2D* pItem = m_hProgressPanel.Get();
        panorama::CPanelPtr<panorama::CPanel2D> hNoItem;
        SetProgressPanelItem(hNoItem);
        m_hProgressPanel.SetClient(pItem);
    } else {
        SetProgressPanelItem(panorama::CPanelPtr<panorama::CPanel2D>(m_hProgressPanel));
    }
}
