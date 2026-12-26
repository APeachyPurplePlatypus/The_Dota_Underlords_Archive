// src: str "animationLayerCycleReset"/"animationLayerOpChanged"/"animationLayerOrderChanged" (client.dll:0x2626e0)
//      and "OnAnimTimeChanged"/"sequenceOpCycleChanged"/"sequenceOpSequenceChanged" (client.dll:0x262730).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class CBaseAnimatingController {
public:
    uint8_t m_State[0xe4]; // +0x00..+0xe4 // RULE-EXCEPTION: filler-member, opaque animating controller prefix
    bool m_bUseAnimGraph;  // +0xe4
};
static_assert(offsetof(CBaseAnimatingController, m_bUseAnimGraph) == 0xe4, "m_bUseAnimGraph offset");

class CSkeletonInstance {
public:
    uint8_t m_NodePrefix[0x3c0];                 // +0x000..+0x3c0 // RULE-EXCEPTION: filler-member, opaque scene node/skeleton prefix
    CBaseAnimatingController* m_pAnimController; // +0x3c0
};
static_assert(offsetof(CSkeletonInstance, m_pAnimController) == 0x3c0, "m_pAnimController offset");

class CGameSceneNode {
public:
    virtual void NodeSlot0() = 0; virtual void NodeSlot1() = 0; virtual void NodeSlot2() = 0; virtual void NodeSlot3() = 0;
    virtual void NodeSlot4() = 0; virtual void NodeSlot5() = 0; virtual void NodeSlot6() = 0; virtual void NodeSlot7() = 0;
    virtual CSkeletonInstance* GetSkeletonInstance() = 0; // slot 8 (+0x40)
};

class C_BaseEntity {
public:
    uint8_t m_EntityPrefix[0x288]; // +0x000..+0x288 // RULE-EXCEPTION: filler-member, opaque entity prefix
    CGameSceneNode* m_pSceneNode;  // +0x288
};
static_assert(offsetof(C_BaseEntity, m_pSceneNode) == 0x288, "m_pSceneNode offset");

class CAnimProxyHost {
public:
    virtual void* s0(); virtual void* s1(); virtual void* s2(); virtual void* s3();
    virtual void* s4(); virtual void* s5(); virtual void* s6(); virtual void* s7();
    virtual void* s8(); virtual void* s9(); virtual void* s10(); virtual void* s11();
    virtual void* s12(); virtual void* s13(); virtual void* s14(); virtual void* s15();
    virtual void* s16(); virtual void* s17(); virtual void* s18(); virtual void* s19();
    virtual void* s20(); virtual void* s21(); virtual void* s22(); virtual void* s23();
    virtual void* s24(); virtual void* s25(); virtual void* s26(); virtual void* s27();
    virtual void* s28(); virtual void* s29(); virtual void* s30(); virtual void* s31();
    virtual void* s32(); virtual void* s33(); virtual void* s34(); virtual void* s35();
    virtual void* s36(); virtual void* s37(); virtual void* s38();
    virtual C_BaseEntity* GetBaseEntity() = 0; // slot 39 (+0x138)
};

// src: str "animationLayerCycleReset"/"animationLayerOpChanged"/"animationLayerOrderChanged" (client.dll:0x2626e0)
void AnimLayerFieldSendProxy(CAnimProxyHost* pHost, const void* pField, const void* pData, const void** ppOut) {
    C_BaseEntity* pEntity = pHost->GetBaseEntity();
    if (!pEntity) {
        memset(ppOut, 0, sizeof(*ppOut));
        return;
    }
    CSkeletonInstance* pSkeleton = pEntity->m_pSceneNode->GetSkeletonInstance();
    CBaseAnimatingController* pCtrl = pSkeleton ? pSkeleton->m_pAnimController : nullptr;
    if (!pCtrl->m_bUseAnimGraph) {
        memset(ppOut, 0, sizeof(*ppOut));
    }
}

// src: str "OnAnimTimeChanged"/"sequenceOpCycleChanged"/"sequenceOpSequenceChanged" (client.dll:0x262730)
void AnimSequenceFieldSendProxy(CAnimProxyHost* pHost, const void* pField, const void* pData, const void** ppOut) {
    C_BaseEntity* pEntity = pHost->GetBaseEntity();
    if (!pEntity) {
        memset(ppOut, 0, sizeof(*ppOut));
        return;
    }
    CSkeletonInstance* pSkeleton = pEntity->m_pSceneNode->GetSkeletonInstance();
    CBaseAnimatingController* pCtrl = pSkeleton ? pSkeleton->m_pAnimController : nullptr;
    if (pCtrl->m_bUseAnimGraph) {
        memset(ppOut, 0, sizeof(*ppOut));
    }
}
