// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (handler registered by the constructor client.dll:0x1e2270 at 0x1e2368),
//      .?AVC_DAC_Reward_Preview@@ (dynamic_cast from .?AVC_BaseEntity@@)
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_reward_preview.h"
#include "source2/client_scene_world_lookup.h"
#include "source2/client_ui_reward_item_scene_panel.h"

void RewardPreview_OnRotated(C_DAC_Reward_Preview* pPreview); // src: client.dll:0x62e7c0 guess: name

// client.dll:0x1e28f0 (276 B) guess: name; the event DACMainUpdate
bool CDAC_UI_RewardItemScenePanel::OnDACMainUpdate() {
    if (m_bItemChanged && GetSceneWorldForGroup(m_worldGroupId))
        ShowItem();
    UpdateRotation();
    if (m_bUserRotated) {
        m_bUserRotated = false;
        if (m_hPreviewEntity.IsValid()) {
            if (C_DAC_Reward_Preview* pPreview = dynamic_cast<C_DAC_Reward_Preview*>(EntityFromHandle(m_hPreviewEntity)))
                RewardPreview_OnRotated(pPreview);
        }
    }
    return true;
}
