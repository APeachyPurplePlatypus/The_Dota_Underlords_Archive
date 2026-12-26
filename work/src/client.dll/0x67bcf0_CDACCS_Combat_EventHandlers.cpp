// src: RTTI .?AVCDACCS_Combat@@ (vtable client.dll:0xe421b8); protobuf CMsgCombatEvent_* (dac_gamemessages.proto).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_dac_combat_handlers.h"

#include "source2/predictioncopy.h"

// src: public Source SDK animation_layer.h / BaseAnimatingOverlay.cpp (IsActive, IsKillMe, FindGestureLayer, RemoveLayer)
enum { MAX_OVERLAYS = 15, ANIM_LAYER_KILLME = 0x0004 };

static inline bool IsKillMe(const CAnimationLayer* pLayer) {
    return (pLayer->m_nFlags & ANIM_LAYER_KILLME) != 0;
}

static inline CAnimationLayer* GetAnimOverlay(C_BaseAnimatingOverlayController* pController, int nLayer) {
    if (nLayer < 0 || nLayer >= pController->m_AnimOverlay.Count())
        return nullptr;
    return &pController->m_AnimOverlay.Element(nLayer);
}

static inline int FindGestureLayer(C_BaseAnimatingOverlayController* pController, int nActivity) {
    for (int i = 0; i < pController->m_AnimOverlay.Count(); i++) {
        CAnimationLayer* pLayer = GetAnimOverlay(pController, i);
        if (pLayer->m_nOrder == MAX_OVERLAYS)
            continue;
        if (IsKillMe(pLayer))
            continue;
        if (pLayer->m_nActivity == -1)
            continue;
        if (pLayer->m_nActivity == nActivity)
            return i;
    }
    return -1;
}

static inline void RemoveLayer(C_BaseAnimatingOverlayController* pController, int nLayer) {
    if (nLayer >= 0 && nLayer < pController->m_AnimOverlay.Count()) {
        CAnimationLayer* pLayers = pController->m_AnimOverlay.Base();
        CAnimationLayer& layer = pController->m_AnimOverlay.Element(nLayer);
        int nOrder = layer.m_nOrder;
        if (nOrder != MAX_OVERLAYS) {
            layer.m_flKillRate = layer.m_op.m_flWeight / 0.2f;
            pLayers[nLayer].m_flKillDelay = 0.0f;
            pLayers[nLayer].m_nFlags |= ANIM_LAYER_KILLME;

            auto* pOwner = pLayers[nLayer].m_pOverlayController;
            auto* pSkeleton = pOwner ? static_cast<CSkeletonInstance*>(pOwner->m_pSkeletonInstance) : nullptr;
            auto* pEntity = pSkeleton ? static_cast<C_BaseEntity*>(pSkeleton->m_pOwner) : nullptr;
            auto* pAnimating = pEntity ? pEntity->GetBaseAnimatingOverlay() : nullptr;
            pAnimating->OnAnimationLayerRemoved(nOrder);
        }
    }
}

// client.dll:0x67bcf0
void CDACCS_Combat::OnAttack(const DACCombatEventContext_t<CMsgCombatEvent_Attack>& context) {
    if (context.m_pSource && context.m_pDetails->attack_projectile_speed() > 0 && context.m_flElapsed < 1.0f)
        context.m_pSource->OnAttackLaunched(context.m_pTarget, context.m_pDetails->attack_projectile_speed());
}

// client.dll:0x67c420
void CDACCS_Combat::OnCancelAttack(const DACCombatEventContext_t<CMsgCombatEvent_CancelAttack>& context) {
    C_DAC_NPC* pNPC = context.m_pSource;
    if (!pNPC)
        return;
    pNPC->m_flLastAttackEndTime = -1.0f;
    pNPC->m_flLastAttackSpeed = 0.0f;
    pNPC->UpdateAnimationState();
}

// client.dll:0x67cad0
void CDACCS_Combat::OnModifierCreate(const DACCombatEventContext_t<CMsgCombatEvent_ModifierCreate>& context) {
    if (context.m_pTarget)
        context.m_pTarget->OnModifierCreated(*context.m_pDetails);
}

// client.dll:0x67caf0
void CDACCS_Combat::OnModifierDestroy(const DACCombatEventContext_t<CMsgCombatEvent_ModifierDestroy>& context) {
    C_DAC_NPC* pNPC = context.m_pTarget;
    if (!pNPC)
        return;

    for (int i = 0; i < pNPC->m_vecModifiers.Count(); i++) {
        if (pNPC->m_vecModifiers[i]->m_nEntIndex == context.m_pDetails->modifier_entindex()) {
            if (pNPC->m_vecModifiers[i]->m_SoundEvent.m_nGuid) {
                g_pSoundOpSystem->StopSoundGuid(pNPC->m_vecModifiers[i]->m_SoundEvent);
                pNPC->m_vecModifiers[i]->m_SoundEvent.m_nGuid = 0;
            }
            delete pNPC->m_vecModifiers[i];
            pNPC->m_vecModifiers.Remove(i);
            break;
        }
    }
    pNPC->UpdateModifierEffects();
    pNPC->UpdateModel();
    pNPC->UpdateAnimationState();
}

// client.dll:0x67cca0
void CDACCS_Combat::OnStopGesture(const DACCombatEventContext_t<CMsgCombatEvent_StopGesture>& context) {
    if (!context.m_pSource)
        return;

    int nActivity = context.m_pDetails->activity();
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(context.m_pSource->m_pGameSceneNode->GetSkeletonForAnim());
    CSkeletonAnimationController* pAnimationController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    auto* pController = dynamic_cast<C_BaseAnimatingOverlayController*>(pAnimationController);
    int nLayer = FindGestureLayer(pController, nActivity);
    if (nLayer != -1)
        RemoveLayer(pController, nLayer);
}
