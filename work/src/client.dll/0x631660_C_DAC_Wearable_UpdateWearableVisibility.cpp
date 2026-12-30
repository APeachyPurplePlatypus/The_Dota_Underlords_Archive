// src: guess - C_DAC_Wearable::SetWearableModel calls this to synchronize animation with its owner.
#include "source2/client_dac_wearable.h"
#include "source2/client_dac_npc.h"
#include "source2/client_base_animating_controller.h"
#include "source2/studio_animation.h"
#include "source2/client_entity_handle_lookup.h"

static C_BaseAnimatingController* ReadController(CGameSceneNode* node)
{
    CSkeletonInstance* skeleton = node->GetSkeletonInstance();
    return skeleton ? static_cast<C_BaseAnimatingController*>(skeleton->m_pAnimationController) : nullptr;
}

static C_BaseAnimatingController* WriteController(CGameSceneNode* node)
{
    auto* skeleton = static_cast<CSkeletonInstance*>(node->GetSkeletonForAnim());
    return skeleton ? static_cast<C_BaseAnimatingController*>(skeleton->m_pAnimationController) : nullptr;
}

static void SetClientSideAnimation(C_BaseAnimatingController* controller, bool enabled)
{
    if (controller->m_bClientSideAnimation != enabled) {
        controller->m_bClientSideAnimation = enabled;
        controller->OnClientSideAnimationChanged();
    }
}

static void SetWearableSequence(CGameSceneNode* node, HSequence sequence)
{
    WriteController(node)->SetSequence(sequence, 0);
}

static HSequence SelectWearableSequence(C_BaseAnimatingController* controller)
{
    constexpr int wearableActivity = 1500;
    auto* handle = static_cast<CAnimModelStrongHandle*>(controller->m_pSkeletonInstance->m_modelState.m_hModel);
    auto* model = handle ? static_cast<CStudioHdr*>(handle->m_pModel) : nullptr;
    if (!model)
        return HSequence(-1);
    return SelectWeightedSequence(model, wearableActivity, controller->GetSequence());
}

void C_DAC_Wearable::UpdateWearableVisibility()
{
    if (CStudioHdr* model = GetModelPtr()) {
        if (auto* owner = dynamic_cast<C_DAC_NPC*>(ClientSystemEntityFromHandle(m_hOwnerEntity))) {
            HSequence sequence = SelectWearableSequence(ReadController(m_pGameSceneNode));
            if (sequence.m_Value == -1)
                sequence = model->GetFirstSequence();
            if (sequence.m_Value != -1) {
                SetClientSideAnimation(WriteController(m_pGameSceneNode), true);
                SetWearableSequence(m_pGameSceneNode, sequence);
                const float playbackRate = ReadController(owner->m_pGameSceneNode)->GetPlaybackRate();
                WriteController(m_pGameSceneNode)->SetPlaybackRate(playbackRate);
                return;
            }
        }
    }
    SetClientSideAnimation(WriteController(m_pGameSceneNode), false);
}
