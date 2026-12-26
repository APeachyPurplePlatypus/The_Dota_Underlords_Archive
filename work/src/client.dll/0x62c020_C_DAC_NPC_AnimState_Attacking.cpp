#define CLIENT_DLL
#include "source2/client_dac_npc_animstate.h"
#include "source2/predictioncopy.h"

// src: guess - slot 3 at client.dll:0xe2ac00 fades the attack layer and clears attachment gestures.
void C_DAC_NPC_AnimState_Attacking::OnExit() {
    int layer = m_nAttackLayer;
    if (layer == -1)
        return;

    auto* controller = dynamic_cast<C_BaseAnimatingOverlayController*>(GetAnimationControllerForUpdate());
    if (layer >= 0 && layer < controller->m_AnimOverlay.Count()) {
        auto* overlays = controller->m_AnimOverlay.Base();
        auto& overlay = controller->m_AnimOverlay.Element(layer);
        int order = overlay.m_nOrder;
        if (order != 15) {
            overlay.m_flKillRate = overlay.m_op.m_flWeight / 0.2f;
            overlays[layer].m_flKillDelay = 0.0f;
            overlays[layer].m_nFlags |= 4;

            auto* owner = overlays[layer].m_pOverlayController;
            auto* skeleton = owner ? static_cast<CSkeletonInstance*>(owner->m_pSkeletonInstance) : nullptr;
            auto* entity = skeleton ? static_cast<C_BaseEntity*>(skeleton->m_pOwner) : nullptr;
            auto* animating = entity ? entity->GetBaseAnimatingOverlay() : nullptr;
            animating->OnAnimationLayerRemoved(order);
        }
    }
    m_nAttackLayer = -1;

    for (auto* attachment : m_pNPC->GetAttachmentEntities()) {
        if (attachment)
            attachment->RemoveAllGestures();
    }
}
