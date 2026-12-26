// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (client.dll vtable 0xd43cc0)
//   OnMouseButtonDown (0x1e25b0, 214 B; slot 14): turning the reward model by dragging.
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_ui_reward_item_scene_panel.h"
#include "source2/tier1/convar.h"

extern ConVar dac_reward_preview_pid_p_factor; // src: client.dll:0x114bd10
extern ConVar dac_reward_preview_pid_i_factor; // src: client.dll:0x114bda0
extern ConVar dac_reward_preview_pid_d_factor; // src: client.dll:0x114be30

// src: guess - OnMouseButtonDown begins a left drag and resets the preview PID controller.
bool CDAC_UI_RewardItemScenePanel::OnMouseButtonDown(const RewardSceneMouseData_t& data) {
    if (data.m_nButton == 0) {
        m_flTargetYaw = m_flYaw;
        m_bUserRotated = true;
        m_bDragging = true;
        m_bDragStarted = true;
        m_bDragMoved = false;
        DragDelta& delta = m_DragDelta;
        delta = {};
        m_flDragTime = 0.0f;
        m_flTargetPitch = 0.0f;
        m_pCamState->Reset();
        m_pCamState = new CRewardSceneCameraState(dac_reward_preview_pid_p_factor.GetFloat(), dac_reward_preview_pid_i_factor.GetFloat(),
                                                  dac_reward_preview_pid_d_factor.GetFloat());
    }
    return RewardScene_BaseOnMouseButton(this, data);
}
