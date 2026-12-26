// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (handler registered by the constructor client.dll:0x1e2270),
//      .?AVC_DAC_Reward_Preview@@ (dynamic_cast from .?AVC_BaseEntity@@)
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_reward_preview.h"
#include "source2/client_ui_reward_item_scene_panel.h"

// client.dll:0x1e3f70
bool CDAC_UI_RewardItemScenePanel::OnSetPreviewsToMute(bool bMute) {
    if (C_DAC_Reward_Preview* pPreview = dynamic_cast<C_DAC_Reward_Preview*>(EntityFromHandle(m_hPreviewEntity)))
        pPreview->m_bMuted = bMute;
    return true;
}
