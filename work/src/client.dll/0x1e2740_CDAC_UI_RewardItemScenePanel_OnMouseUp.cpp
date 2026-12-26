// src: RTTI - CDAC_UI_RewardItemScenePanel, client.dll vtable 0xd43cc0.
#include "source2/client_ui_reward_item_scene_panel.h"
#include "source2/client_entities.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/convar.h"

extern ConVar dac_reward_preview_spin_drag; // src: str - client.dll:0x01a2c0

// src: guess - Panorama OnMouseUp ends dragging and carries spin into the preview.
bool CDAC_UI_RewardItemScenePanel::OnMouseUp(const panorama::MouseData_t& code) {
    m_bDragging = false;
    m_bDragSuppressed = false;
    m_bDragState98 = false;
    if (code.m_nButton == 0) {
        const float elapsed = ReadClientCurTime() - m_flLastUpdateTime;
        m_flTargetSpin += (m_flDeltaX / elapsed) * dac_reward_preview_spin_drag.GetFloat() * 1.5f;
    }
    return CDAC_UI_RewardItemScenePanelBase::OnMouseUp(code);
}
