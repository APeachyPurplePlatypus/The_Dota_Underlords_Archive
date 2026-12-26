// src: str "Warning: post graph IK tag was set to 'fire' versus having discrete start/stop: this results in a no-op!\n",
//      "Warning: post graph IK chain blend tag was set to 'fire' ..."; registered as listeners at client.dll:0x76f970
#include "source2/client_entities.h"
#include "source2/client_wrapped_interpolated_var.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/skeleton_post_graph_ik.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsgFormat, ...); // src: imp:tier0.dll!Warning

inline int32_t InterpolationMode() { // guess: name
    return g_InterpContextStack.Count() == 0 ? 0 : g_InterpContextStack.Tail().m_nMode;
}

// client.dll:0x7757b0
void CSkeletonInstance::OnPostGraphIKTag(IPostGraphIKTag* pTag, const int32_t* pEvent) {
    switch (*pEvent) {
    case ANIM_TAG_STARTED: {
        float flBlend = pTag->GetMasterBlendValue();
        if (m_flIkMasterBlendValueCache != flBlend)
            m_flIkMasterBlendValueCache = flBlend;
        break;
    }
    case ANIM_TAG_ENDED:
        if (m_flIkMasterBlendValueCache != -1.0f)
            m_flIkMasterBlendValueCache = -1.0f;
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

// client.dll:0x7758f0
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
