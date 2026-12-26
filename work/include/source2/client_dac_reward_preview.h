#pragma once

#include "client_dac_underlord.h"

// src: schema - client.dll C_DAC_Reward_Preview, prefix through the clicker state
class C_DAC_Reward_Preview : public C_BaseAnimating {
public:
    CBaseHandle m_hScene;
    uint8_t m_nDacItemIndex[16]; // schema span up to m_IdleActivity
    uint32_t m_IdleActivity;
    int32_t m_nClickerStartHealth;
    int32_t m_nClickerHealth;
    uint8_t m_Opaque8B8[0x44]; // +0x8b8..+0x8fc // RULE-EXCEPTION: filler-member, opaque preview state before m_bMuted
    bool m_bMuted;             // +0x8fc guess: name (event "DACSetPreviewsToMute", client.dll:0x1e3f70)

    // src: guess - slot 224 of client.dll vtable 0xe2a120. Callers 0x5f5fb2 and 0x6306f2 pass a flag in dl.
    void RefreshAnimation(bool bForce) override;

private:
    IUnderlordAnimController* GetController() {
        auto skeleton = reinterpret_cast<IUnderlordSceneNode*>(m_pGameSceneNode)->GetSkeleton();
        return skeleton ? skeleton->m_pAnimController : nullptr;
    }

    void ResetSequence(CUnderlordHSeq sequence) {
        GetController()->ResetSequence(sequence.m_iValue, 1);
    }

    CUnderlordHSeq SelectSequence(int activity) const {
        auto skeleton = reinterpret_cast<IUnderlordSceneNode*>(m_pGameSceneNode)->GetSkeletonConst();
        auto controller = skeleton ? skeleton->m_pAnimController : nullptr;
        auto ref = controller->m_pSkeleton->m_pModelRef;
        auto model = ref ? ref->m_pModel : nullptr;
        if (model)
            return Underlord_SelectWeightedSequence(model, activity, controller->GetModifiers().m_nValue);
        return CUnderlordHSeq();
    }
};

static_assert(offsetof(C_DAC_Reward_Preview, m_IdleActivity) == 0x8ac, "idle activity");
static_assert(offsetof(C_DAC_Reward_Preview, m_nClickerStartHealth) == 0x8b0, "start health");
static_assert(offsetof(C_DAC_Reward_Preview, m_nClickerHealth) == 0x8b4, "current health");
static_assert(offsetof(C_DAC_Reward_Preview, m_bMuted) == 0x8fc, "muted");
