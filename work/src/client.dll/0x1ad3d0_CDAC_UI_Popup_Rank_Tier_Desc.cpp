// src: RTTI (.?AVCDAC_UI_Popup_Rank_Tier_Desc@@ in client.dll:0x1ad3d0)
// Reconstructed CDAC_UI_Popup_Rank_Tier_Desc::OnKeyDown.

#include "../../include/source2/client_dac_ui_popup_rank_tier_desc.h"

bool CDAC_UI_Popup_Rank_Tier_Desc::OnKeyDown(const CRankTierDescInputEvent& ev) {
    if (ev.m_nButtonCode == 0x46) {
        ClosePopup(nullptr);
        return true;
    }
    return false;
}
