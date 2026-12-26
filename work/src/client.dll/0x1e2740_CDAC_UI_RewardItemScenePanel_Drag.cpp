// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (client.dll vtable 0xd43cc0)
//   OnMouseButtonUp (0x1e2740, 180 B; slot 15): turning the reward model by dragging.
#define CLIENT_DLL
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_ui_reward_item_scene_panel.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar dac_reward_preview_spin_drag; // src: client.dll:0x114baa0

constexpr float THROW_DISTANCE_SCALE = 1.5f; // guess: name

// client.dll:0x1e2740 (180 B)
bool CDAC_UI_RewardItemScenePanel::OnMouseButtonUp(const RewardSceneMouseData_t& data) {
    m_bDragging = false;
    m_bDragMoved = false;
    m_bDragSpinning = false;
    if (data.m_nButton == 0) {
        m_flTargetYaw += m_flDragDeltaX / (ReadClientCurTime() - m_flDragStartTime) * dac_reward_preview_spin_drag.GetFloat() * THROW_DISTANCE_SCALE;
    }
    return RewardScene_BaseOnMouseButton(this, data);
}
