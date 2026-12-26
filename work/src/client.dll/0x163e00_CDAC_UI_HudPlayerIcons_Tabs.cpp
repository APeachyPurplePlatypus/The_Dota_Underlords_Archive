// src: RTTI .?AVCDAC_UI_HudPlayerIcons@@ (handlers registered by the constructor client.dll:0x162bc0);
//      str "ShowSynergies", "ShowItems", "ShowBattleStats"
#include "source2/client_ui_dps_chart.h"
#include "source2/client_ui_inventory.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"

// client.dll:0x163e00
bool CDAC_UI_HudPlayerIcons::OnShowItemsTab() {
    if (m_pItems->m_nNumItems == 0)
        return true;

    if (g_pDACUIMain->m_bCondensedLayout) {
        m_bFieldA0 = !m_bFieldA0;
        m_bFieldA1 = false;
        m_bFieldA2 = false;
    }
    m_pPanel->SetHasClass("ShowSynergies", m_bFieldA1);
    m_pPanel->SetHasClass("ShowItems", m_bFieldA0);
    m_pPanel->SetHasClass("ShowBattleStats", m_bFieldA2);
    m_pPanel->ApplyStyles(true);
    m_pItemsSection->m_pPanel->InvalidateSizeAndPosition();
    return true;
}

// client.dll:0x163ed0
bool CDAC_UI_HudPlayerIcons::OnShowSynergiesTab() {
    if (m_nField24 == 0)
        return true;

    if (g_pDACUIMain->m_bCondensedLayout) {
        m_bFieldA1 = !m_bFieldA1;
        m_bFieldA0 = false;
        m_bFieldA2 = false;
    }
    m_pPanel->SetHasClass("ShowSynergies", m_bFieldA1);
    m_pPanel->SetHasClass("ShowItems", m_bFieldA0);
    m_pPanel->SetHasClass("ShowBattleStats", m_bFieldA2);
    m_pPanel->ApplyStyles(true);
    return true;
}

// client.dll:0x163f80
bool CDAC_UI_HudPlayerIcons::OnShowBattleStatsTab() {
    if (!m_pDPS->m_Snapshot.has_snapshot_time())
        return true;

    if (g_pDACUIMain->m_bCondensedLayout) {
        m_bFieldA2 = !m_bFieldA2;
        m_bFieldA0 = false;
        m_bFieldA1 = false;
    }
    m_pPanel->SetHasClass("ShowSynergies", m_bFieldA1);
    m_pPanel->SetHasClass("ShowItems", m_bFieldA0);
    m_pPanel->SetHasClass("ShowBattleStats", m_bFieldA2);
    m_pPanel->ApplyStyles(true);
    return true;
}
