// src: client.dll:0x7cc560 (983 B); str "RestoreData:%32.32s [orig]"; public Source SDK game/client/c_baseentity.cpp C_BaseEntity::RestoreData
#include <string.h>
#include "source2/prediction_entity_data.h"
#include "source2/client_devtest_hierarchy.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/tier1/fmtstr.h"

extern bool g_bAnimGraphRestoreFlag; // src: client.dll:0x10aeb30 guess: name

// The same steps are expanded in CCollisionProperty::ComputeRotationExpandedSequenceBounds (client.dll:0x833ce0, server.dll:0x805aa0).
// guess: name
inline IHierarchyAnimController* GetControllerForAnim(C_BaseAnimating* p) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(p->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<IHierarchyAnimController*>(pSkeleton->m_pAnimationController) : nullptr;
}
inline bool IsUsingClientSideAnimation(C_BaseAnimating* p) { // public SDK C_BaseAnimating (c_baseanimating.h)
    CSkeletonInstance* pSkeleton = p->m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    return pController->m_bClientSideAnimation;
}
// The slots behind the declared ones. guess: names; called with these arguments at client.dll:0x7cc058..0x7cc0a0, 0x7cc6e9, 0x7cc8d5.
class IAnimGraphPrediction : public IAnimGraphSavePrimary {
public:
    virtual void v46(); virtual void v47();
    virtual void RestoreForPrediction(int nFlags, bool b); // slot 48
    virtual void SaveForPrediction(int nFlags); // slot 49
    virtual void ResetForPrediction(); // slot 50
};

// public SDK C_BaseEntity::entindex; the RestoreData of the SDK passes entindex() to TransferData
inline EntIndex_t entindex(const C_BaseEntity* pEntity) {
    EntIndex_t nIndex = pEntity->GetEntityIndex();
    return nIndex;
}

void C_BaseEntity::RestoreData(const char* context, int slot, int type) {
    if (!m_pIntermediateData)
        return;
    IPredictionCopyable* src = slot == SLOT_ORIGINALDATA ? &m_pIntermediateData->m_OriginalData : m_pIntermediateData->GetPredictedFrame(slot);
    if (!src)
        return;

    const int savedEFlagsMask = 0x8000;
    int savedEFlags = m_iEFlags & savedEFlagsMask;

    CPredictionCopy copyHelper(type, this, src, CPredictionCopy::TRANSFERDATA_COPYONLY);
    CFmtStr sz;
    if (slot == SLOT_ORIGINALDATA)
        sz.sprintf("RestoreData:%32.32s [orig]", context);
    else
        sz.sprintf("RestoreData:%32.32s [%4d]", context, slot);

    C_BaseAnimating* pAnimating = GetBaseAnimating();
    if (pAnimating && IsUsingClientSideAnimation(pAnimating)) {
        CAnimGraphInstanceRef graph(static_cast<CAnimGraphSaveableInstance*>(GetControllerForAnim(pAnimating)->m_pAnimGraph));
        if (graph) {
            if (src->GetTick() > 0 && src->GetTick() <= m_nAnimGraphNetVarCreationCommandNumber)
                static_cast<IAnimGraphPrediction*>(static_cast<IAnimGraphSavePrimary*>(graph.Get()))->ResetForPrediction();
        }
    }
    copyHelper.TransferData(sz, entindex(this).m_nValue, GetPredDescMap());
    if (type != PC_NETWORKED_ONLY) {
        src->GetTick(); // the shipped call does not use the result (client.dll:0x7cc7b2)
        RestorePredictedScriptFloats();
    }

    if (pAnimating && IsUsingClientSideAnimation(pAnimating)) {
        CAnimGraphInstanceRef graph(static_cast<CAnimGraphSaveableInstance*>(GetControllerForAnim(pAnimating)->m_pAnimGraph));
        if (graph) {
            int nFlags = 0;
            if (type == PC_NON_NETWORKED_ONLY || type == PC_EVERYTHING)
                nFlags |= 4;
            if (type == PC_NETWORKED_ONLY || type == PC_EVERYTHING)
                nFlags |= 2;
            // slot 115: name not known
            if (!v115() || (v115() && g_bAnimGraphRestoreFlag))
                nFlags |= 1;
            static_cast<IAnimGraphPrediction*>(static_cast<IAnimGraphSavePrimary*>(graph.Get()))->RestoreForPrediction(nFlags, true);
        }
    }

    m_iEFlags &= ~savedEFlagsMask;
    m_iEFlags |= savedEFlags;
}
