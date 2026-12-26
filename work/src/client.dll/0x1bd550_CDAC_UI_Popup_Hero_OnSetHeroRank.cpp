// src: RTTI .?AVCDAC_UI_Popup_Hero@@ (handler registered by the constructor client.dll:0x1bb220); str "UnitRank%d"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0x1bd550
bool CDAC_UI_Popup_Hero::OnSetHeroRank(int nRank) {
    if (nRank < 1 || nRank > 3)
        return false;
    SwitchClass("UnitRankSwitch", CFmtStr("UnitRank%d", nRank));
    m_nHeroRank = nRank;
    m_bUnitPending = true;
    return true;
}
