#define CLIENT_DLL
#include "source2/client_dac_npc_animstate.h"
#include "source2/predictioncopy.h"
#include "source2/tier0_memalloc.h"

static constexpr int kInactiveOrder = 15;

static CSkeletonAnimationController* GetController(CSkeletonInstance* skeleton) {
    return skeleton ? skeleton->m_pAnimationController : nullptr;
}

static CSkeletonAnimationController* GetControllerForUpdate(CGameSceneNode* node) {
    return GetController(static_cast<CSkeletonInstance*>(node->GetSkeletonForAnim()));
}

static bool IsLayerIndexValid(const C_BaseAnimatingOverlayController* controller, int layer) {
    return layer >= 0 && layer < controller->m_AnimOverlay.Count();
}

static CAnimationLayer* FindLayer(C_BaseAnimatingOverlayController* controller, int layer) {
    auto& layers = controller->m_AnimOverlay;
    if (!IsLayerIndexValid(controller, layer))
        return nullptr;
    return &layers.Element(layer);
}

static bool IsActiveLayer(CGameSceneNode* node, int layer) {
    auto* controller = dynamic_cast<C_BaseAnimatingOverlayController*>(GetController(node->GetSkeletonInstance()));
    return IsLayerIndexValid(controller, layer) && FindLayer(controller, layer)->m_nOrder != kInactiveOrder;
}

static void FadeOutLayer(CGameSceneNode* node, int layer) {
    auto* controller = dynamic_cast<C_BaseAnimatingOverlayController*>(GetControllerForUpdate(node));
    auto& layers = controller->m_AnimOverlay;
    if (!IsLayerIndexValid(controller, layer))
        return;

    auto* overlays = layers.Base();
    auto& overlay = layers.Element(layer);
    int order = overlay.m_nOrder;
    if (order == kInactiveOrder)
        return;

    constexpr int kKillLayer = 4;
    constexpr float fadeDurationSeconds = 0.2f;
    overlay.m_flKillRate = overlay.m_op.m_flWeight / fadeDurationSeconds;
    overlays[layer].m_flKillDelay = 0.0f;
    overlays[layer].m_nFlags |= kKillLayer;

    auto* owner = overlays[layer].m_pOverlayController;
    auto* skeleton = owner ? static_cast<CSkeletonInstance*>(owner->m_pSkeletonInstance) : nullptr;
    auto* entity = skeleton ? static_cast<C_BaseEntity*>(skeleton->m_pOwner) : nullptr;
    auto* animating = entity ? entity->GetBaseAnimatingOverlay() : nullptr;
    animating->OnAnimationLayerRemoved(order);
}

// src: guess - client.dll:0x625690 advances the NPC animation and consumes one-shot requests.
void C_DAC_NPC::UpdateAnimationState() {
    GetControllerForUpdate(m_pGameSceneNode)->SetAnimationListFlag4(false);
    if (m_nAbilityLayer != -1 && !IsActiveLayer(m_pGameSceneNode, m_nAbilityLayer))
        m_nAbilityLayer = -1;

    constexpr int abilityLayerState = 4;
    bool keepAbilityLayer = m_nState == abilityLayerState || m_nState == DAC_NPC_STATE_CAPTURE;
    if (!keepAbilityLayer && m_nAbilityLayer != -1) {
        FadeOutLayer(m_pGameSceneNode, m_nAbilityLayer);
        m_nAbilityLayer = -1;
    }

    auto* next = m_pAnimState ? m_pAnimState->Update() : nullptr;
    if (!next) {
        next = new C_DAC_NPC_AnimState_Idle(this);
        auto* replacement = next->Update();
        if (replacement != next && replacement) {
            delete next;
            next = replacement;
        }
    }

    if (next != m_pAnimState) {
        if (m_pAnimState) {
            m_pAnimState->OnExit();
            delete m_pAnimState;
        }
        m_pAnimState = next;
        next->OnEnter();
    }

    m_bPlayPlacedOnBoardAnim = false;
    m_bPlaySpawnAnim = false;
    m_bPlayTeleportIn = false;
}
