// src: str "Warning: post graph IK tag was set to 'fire' versus having discrete start/stop: this results in a no-op!\n",
//      "Warning: post graph IK chain blend tag was set to 'fire' ..."; registered as listeners at server.dll:0x78a950.
//      Client twins: client.dll:0x7757b0, 0x7758f0.
#include "source2/server_entities.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/server_skeleton_material_group.h"
#include "source2/skeleton_post_graph_ik.h"
#include "include/networkvar_plain_member.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsgFormat, ...); // src: imp:tier0.dll!Warning

inline int32_t InterpolationMode() { return 1; } // guess: name; the client reads its interpolation context here

struct CSkeletonInstance_NetworkVar_m_flIkMasterBlendValueCache {
    static void NetworkStateChanged(void* pVar, ChangeAccessorFieldPathIndex_t nPathIndex = ChangeAccessorFieldPathIndex_t()) {
        const uint32_t nOffset = offsetof(CSkeletonInstance, m_flIkMasterBlendValueCache);
        ISceneNodeNetworkState* pOuter = reinterpret_cast<ISceneNodeNetworkState*>(static_cast<char*>(pVar) - nOffset);
        pOuter->NetworkStateChanged(nOffset, -1, nPathIndex);
    }
};

inline void SetIkMasterBlendValue(CSkeletonInstance* pSkeleton, float flBlend) { // guess: name
    SetNetworkVar<CSkeletonInstance_NetworkVar_m_flIkMasterBlendValueCache>(pSkeleton->m_flIkMasterBlendValueCache, flBlend);
}

// server.dll:0x78eec0
void CSkeletonInstance::OnPostGraphIKTag(IPostGraphIKTag* pTag, const int32_t* pEvent) {
    switch (*pEvent) {
    case ANIM_TAG_STARTED:
        SetIkMasterBlendValue(this, pTag->GetMasterBlendValue());
        break;
    case ANIM_TAG_ENDED:
        SetIkMasterBlendValue(this, -1.0f);
        break;
    }

    if (!m_pIKSolver)
        return;
    switch (*pEvent) {
    case ANIM_TAG_FIRED:
        Warning("Warning: post graph IK tag was set to 'fire' versus having discrete start/stop: this results in a no-op!\n");
        break;
    case ANIM_TAG_STARTED:
        m_pIKSolver->EnableIK(m_pIKContext, InterpolationMode(), pTag->GetMasterBlendValue());
        break;
    case ANIM_TAG_ENDED:
        m_pIKSolver->DisableIK(m_pIKContext, InterpolationMode());
        break;
    }
}

// server.dll:0x78eff0
void CSkeletonInstance::OnPostGraphIKChainBlendTag(IPostGraphIKChainBlendTag* pTag, const int32_t* pEvent) {
    if (!m_pIKSolver)
        return;
    IKChainId_t chainId = g_pAnimationSystem->GetIKChainId(pTag->GetChainName().Get());
    // the order of the cases is that of the shipped code: only "ended" first matches both modules
    switch (*pEvent) {
    case ANIM_TAG_FIRED:
        Warning("Warning: post graph IK chain blend tag was set to 'fire' versus having discrete start/stop: this results in a no-op!\n");
        break;
    case ANIM_TAG_ENDED:
        m_pIKSolver->BlendChain(m_pIKContext, InterpolationMode(), chainId, pTag->GetBlendOutDuration());
        break;
    case ANIM_TAG_STARTED:
        m_pIKSolver->BlendChain(m_pIKContext, InterpolationMode(), chainId, pTag->GetBlendInDuration());
        break;
    }
}
