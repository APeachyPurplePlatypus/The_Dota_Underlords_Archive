// src: RTTI (.?AVC_BaseFlex@@ / .?AVC_EconWearable@@ slot 264 +0x840) - C_BaseFlex::StartSceneEvent (client.dll:0x7d5420, 336 B)
// Public Source SDK 2013 game/client/c_baseflex.cpp (C_BaseFlex::StartSceneEvent).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/choreo_scene.h"
#include "source2/client_base_animating_sequence.h"
#include "source2/server_entities.h"

// client.dll:0x7d5420 (336 B, 3 chunks)
bool BaseFlex_StartSceneEvent(C_BaseFlex* pSelf, CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event, CChoreoActor* actor, C_BaseEntity* pTarget) {
    (void)scene;
    (void)pTarget;
    switch (event->GetType()) {
    case CChoreoEvent::SEQUENCE: {
        if (!info->m_bClientSide)
            return false;
        HSequence hSeq = LookupSequence(pSelf, event->GetParameters());
        int32_t nSeq = hSeq.m_Value;
        info->m_hSequence = nSeq;
        if (IsValidSequence(GetAnimationController(pSelf), HSequence(nSeq))) {
            info->m_pActor = actor;
            return true;
        }
        return false;
    }
    case CChoreoEvent::FLEXANIMATION:
        info->m_flWeight = 1.0f;
        return true;
    case CChoreoEvent::SPEAK:
        if (info->m_bClientSide)
            return true;
        break;
    case CChoreoEvent::EXPRESSION:
        return true;
    default:
        break;
    }
    return false;
}
