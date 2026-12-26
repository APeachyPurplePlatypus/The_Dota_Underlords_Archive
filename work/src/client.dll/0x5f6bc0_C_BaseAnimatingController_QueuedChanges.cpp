// src: str "playbackRateChanged", "clientSideAnimCycleReset", "OnBaseLayerSequenceChanged" (callbacks registered for
//      "CBaseAnimatingController" at client.dll:0x2fa0b3), "cl_anim_queue_changes" (client.dll:0x30240); RTTI
//      CFunctor2<void(*)(CEntityHandle, float), CEntityHandle, float, CRefCounted1<...>> (vtable client.dll:0xe1cb90).
// guess: names of the functions that run from the queue.

// The shipped class is called CEntityHandle (RTTI above; "CBaseHandle" occurs in no type name of either module), while
// tier1_containers.h has it as CBaseHandle with CEntityHandle as an alias. The functor type names need the true name.
#define CBaseHandle CEntityHandle
#include "source2/client_base_animating_controller.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/entity_handle_set.h"
#include "source2/studio_sequence.h"
#include "source2/tier1/callqueue.h"
#include "source2/tier1/convar.h"

extern ConVar cl_anim_queue_changes;               // src: client.dll:0x1153ae0
extern CCallQueue g_ClientCallQueue;               // src: client.dll:0x10b9e30; guess: name

inline CEntityHandle HandleOfEntity(const C_BaseEntity* pEntity) { // guess: name (public SDK CHandle<T>(const T*))
    CEntityHandle hEntity;
    SetHandleFromEntity(hEntity, pEntity);
    return hEntity;
}

// The animation controller of an animating entity, or null. guess: name
inline C_BaseAnimatingController* AnimatingController(C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<C_BaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// client.dll:0x5f6bc0. Queued by the callback for a changed sequence of the base layer (client.dll:0x5f74d0).
void QueuedChangeSequence(CEntityHandle hEntity, HSequence hSequence) {
    C_BaseEntity* pEntity = ClientEntityFromHandle(hEntity);
    if (pEntity && pEntity->GetBaseAnimating()) {
        C_BaseAnimatingController* pController = AnimatingController(pEntity->GetBaseAnimating());
        if (pController)
            pController->ChangeSequence(hSequence);
    }
}

// client.dll:0x5f6c60
static void QueuedClientSideAnimCycleReset(CEntityHandle hEntity) {
    C_BaseEntity* pEntity = ClientEntityFromHandle(hEntity);
    if (pEntity && pEntity->GetBaseAnimating()) {
        C_BaseAnimatingController* pController = AnimatingController(pEntity->GetBaseAnimating());
        if (pController)
            pController->ClientSideAnimCycleReset();
    }
}

// client.dll:0x5f6d10
static void QueuedSetPlaybackRate(CEntityHandle hEntity, float flPlaybackRate) {
    C_BaseEntity* pEntity = ClientEntityFromHandle(hEntity);
    if (pEntity && pEntity->GetBaseAnimating()) {
        C_BaseAnimatingController* pController = AnimatingController(pEntity->GetBaseAnimating());
        if (pController)
            pController->SetPlaybackRate(flPlaybackRate);
    }
}

// client.dll:0x5f6dc0
void C_BaseAnimatingController::OnClientSideAnimCycleReset(void* pField, const int32_t& nSequenceParity) {
    int32_t nNew = nSequenceParity;
    int32_t nOld = m_nNewSequenceParity;
    if (nOld != nNew)
        m_nNewSequenceParity = nNew;
    if (!m_bClientSideAnimation || nNew == nOld)
        return;
    if (cl_anim_queue_changes.GetBool() && !GetOwner()->m_bPredictable)
        g_ClientCallQueue.QueueCall(QueuedClientSideAnimCycleReset, HandleOfEntity(GetOwner()));
    else
        ClientSideAnimCycleReset();
}

// client.dll:0x5f7170
void C_BaseAnimatingController::OnPlaybackRateChanged(void* pField, const float& flPlaybackRate) {
    if (cl_anim_queue_changes.GetBool() && m_bClientSideAnimation && !GetOwner()->m_bPredictable)
        g_ClientCallQueue.QueueCall(QueuedSetPlaybackRate, HandleOfEntity(GetOwner()), flPlaybackRate);
    else
        SetPlaybackRate(flPlaybackRate);
}
