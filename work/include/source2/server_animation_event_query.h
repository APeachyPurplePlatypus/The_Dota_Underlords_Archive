#pragma once
// src: the query object of the animation event search, built by CBaseAnimatingController (server.dll:0x6fd79a..0x6fd869) and
//      CAnimationLayer (0x6edcbb..0x6edd78) and read by server.dll:0xba0f10. guess: all names here
#include "server_animating_controller.h"
#include "studio_hdr.h"

struct AnimationEvent_t; // 0x30 bytes (server.dll:0x700d24)

enum { ANIMATION_BASE_LAYER = INT32_MIN }; // the layer of a query for the base sequence (server.dll:0x6fd804)

struct AnimationEventQuery_t {
    AnimationEventQuery_t() : m_nEntity(-1) {} // guess: the value; both users fill every member and the store is gone

    CSkeletonInstance* m_pSkeleton;
    CStudioHdr* m_pStudioHdr;
    HSequence m_hSequence;
    int32_t m_nLayer;
    float m_flLastEventCycle;
    float m_flCycle;
    float m_flAnimTime;
    float m_flLastEventAnimTime;
    bool m_bServer; // chooses the event flag the search tests (server.dll:0xba1010)
    CEntityIndex m_nEntity;
    int32_t m_nTickCount;
    float m_flCurTime;

    int FindEvents(int nMaxEvents, AnimationEvent_t* pEvents) const; // src: server.dll:0xba0f10
};
static_assert(sizeof(AnimationEventQuery_t) == 0x38, "AnimationEventQuery_t size");
