// AnimationEventQuery_t::FindEvents - gathers animation events across a cycle interval.
// src: server.dll:0xba0f10 / client.dll:0xaf0020 (531 B x2 = 1,062 B);
//      called by CBaseAnimatingController::GetAnimationEvents (server.dll:0x6fd77a @ 0x6fd869)
//      and CAnimationLayer::GetAnimationEvents (server.dll:0x6edcb4 @ 0x6edd7e);
//      public Source SDK 2013 game/shared/animation.cpp (STUDIO_EVENT, SetEventIndexForSequence, GetAnimationEvent).
// Canonical recipe: game static-lib side (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_animation_event_query.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"

#define STUDIO_EVENT 0x2000 // SDK name (public/studio.h)
#define AE_TYPE_SERVER_FLAG 0x01 // src: server.dll:0xba1016 (tested when m_bServer != 0)
#define AE_TYPE_CLIENT_FLAG 0x10 // src: server.dll:0xba101c (tested when m_bServer == 0)

// src: server.dll:0xba1008..0xba10d0 (stride 0x28), 0xba2a17 (+0x20 pszEventName); public SDK studio.h mstudioevent_t
struct mstudioevent_t {
    int32_t m_nFrame;         // +0x00 guess: name (SDK mstudioevent_t::frame)
    float cycle;              // +0x04 src: server.dll:0xba1036, 0xba10a1
    int32_t event;            // +0x08 src: server.dll:0xba10a6
    int32_t type;             // +0x0c src: server.dll:0xba1016, 0xba101c, 0xba10b3
    KeyValues3 options;       // +0x10 src: server.dll:0xba10ab (&pEvent->options -> AnimationEvent_t::options)
    const char* pszEventName; // +0x20 src: server.dll:0xba2a17
};
static_assert(offsetof(mstudioevent_t, cycle) == 0x04, "mstudioevent_t::cycle");
static_assert(offsetof(mstudioevent_t, options) == 0x10, "mstudioevent_t::options");
static_assert(offsetof(mstudioevent_t, pszEventName) == 0x20, "mstudioevent_t::pszEventName");
static_assert(sizeof(mstudioevent_t) == 0x28, "mstudioevent_t size");

// src: server.dll:0xba1095..0xba10bf (0x30 B record populated by AnimationEventQuery_t::FindEvents)
struct AnimationEvent_t {
    int32_t event;                   // +0x00
    KeyValues3* options;             // +0x08
    float cycle;                     // +0x10
    float eventtime;                 // +0x14
    int32_t type;                    // +0x18
    CSkeletonInstance* m_pSkeleton;  // +0x20
    int32_t m_nLayer;                // +0x28
    bool m_bHandled;                 // +0x2c
};
static_assert(offsetof(AnimationEvent_t, eventtime) == 0x14, "AnimationEvent_t::eventtime");
static_assert(offsetof(AnimationEvent_t, m_pSkeleton) == 0x20, "AnimationEvent_t::m_pSkeleton");
static_assert(offsetof(AnimationEvent_t, m_nLayer) == 0x28, "AnimationEvent_t::m_nLayer");
static_assert(offsetof(AnimationEvent_t, m_bHandled) == 0x2c, "AnimationEvent_t::m_bHandled");
static_assert(sizeof(AnimationEvent_t) == 0x30, "AnimationEvent_t size");

// src: guess - gathers animation events triggered between m_flLastEventCycle and m_flCycle into pEvents (server.dll:0xba0f10, client.dll:0xaf0020)
int AnimationEventQuery_t::FindEvents(int nMaxEvents, AnimationEvent_t* pEvents) const {
    if (m_flLastEventCycle == m_flCycle) {
        return 0;
    }

    CStudioHdr* pStudioHdr = m_pStudioHdr;
    if (!pStudioHdr || !pStudioHdr->IsValidSequence(m_hSequence)) {
        return 0;
    }

    ISequence* pSeq = pStudioHdr->pSeqdesc(m_hSequence);
    if (pSeq->GetNumEvents() == 0) {
        return 0;
    }

    int nCount = 0;
    float flMinTime = (m_flAnimTime < m_flLastEventAnimTime) ? m_flAnimTime : m_flLastEventAnimTime;
    if (!pSeq->IsFlagSet(STUDIO_EVENT)) {
        SetEventIndexForSequence(pSeq);
    }

    mstudioevent_t* pEvent = pSeq->GetEvent(0);
    bool bLooping = pSeq->IsLooping();

    for (int i = 0; i < pSeq->GetNumEvents(); ++i, ++pEvent) {
        if (m_bServer) {
            if ((pEvent->type & AE_TYPE_SERVER_FLAG) == 0) {
                continue;
            }
        } else {
            if ((pEvent->type & AE_TYPE_CLIENT_FLAG) == 0) {
                continue;
            }
        }

        float flOldCycle = m_flLastEventCycle;
        float flEnd = m_flCycle;
        float flEventCycle = pEvent->cycle;
        if (flOldCycle < m_flCycle) {
            if (!(flEventCycle == 1.0f && !bLooping && m_flCycle == 1.0f) &&
                !(flOldCycle <= flEventCycle && m_flCycle > flEventCycle)) {
                continue;
            }
        } else if (flOldCycle > m_flCycle) {
            flEnd += 1.0f;
            if (flOldCycle > flEventCycle) {
                if (m_flCycle <= flEventCycle) {
                    continue;
                }
                flEventCycle += 1.0f;
            }
        } else {
            continue;
        }

        float flEventTime = ((flEventCycle - flOldCycle) / (flEnd - flOldCycle)) * (m_flLastEventAnimTime - flMinTime) + flMinTime;
        AnimationEvent_t* pOut = &pEvents[nCount++];
        pOut->eventtime = flEventTime;
        pOut->m_pSkeleton = m_pSkeleton;
        pOut->cycle = pEvent->cycle;
        pOut->event = pEvent->event;
        pOut->options = &pEvent->options;
        pOut->type = pEvent->type;
        pOut->m_nLayer = m_nLayer;
        pOut->m_bHandled = false;
        if (nCount >= nMaxEvents) {
            break;
        }
    }

    return nCount;
}
