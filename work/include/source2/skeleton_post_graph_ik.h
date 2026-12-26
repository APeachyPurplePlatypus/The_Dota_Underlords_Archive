#pragma once
// Inverse kinematics that run after the animation graph of a skeleton instance, and the graph tags that control them.
// src: str "IPostGraphIKTag::MyTypeID", "IPostGraphIKChainBlendTag::MyTypeID"; client.dll:0x7757b0, 0x7758f0, 0x76f970
//      (server.dll twins: 0x78eec0, 0x78eff0, 0x78a950). guess: member and parameter names.
#include <stdint.h>
#include "source2/anim_tag_listener_helper.h"
#include "source2/tier1/utlstring.h"

// What a graph reports about a tag: a tag without duration fires once, the others start and end.
enum AnimTagEvent_t { // guess: names
    ANIM_TAG_FIRED = 0,
    ANIM_TAG_STARTED = 1,
    ANIM_TAG_ENDED = 2,
};

// Made from the name of a chain by IAnimationSystem slot 60. guess: name.
// guess: width, inferred from the stack layout of client 0x7758f0 and server 0x78eff0
struct IKChainId_t {
    IKChainId_t() {}
    uint64_t m_nId;
};

// The solver a skeleton instance has while IK runs; its address is client.dll CSkeletonInstance +0x3e8.
class IPostGraphIKSolver {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void Reset(void* pContext, int32_t nReason); // slot 5 (+0x28) guess: names; called with 1 when the entity is teleported (server.dll:0x6f8b46)
    virtual void v06();
    virtual void EnableIK(void* pContext, int32_t nTick, float flBlendDuration);  // slot 7 (+0x38)
    virtual void DisableIK(void* pContext, int32_t nTick);                         // slot 8 (+0x40)
    virtual void BlendChain(void* pContext, int32_t nTick, const IKChainId_t& chainId, float flBlendDuration); // slot 9 (+0x48)
};
