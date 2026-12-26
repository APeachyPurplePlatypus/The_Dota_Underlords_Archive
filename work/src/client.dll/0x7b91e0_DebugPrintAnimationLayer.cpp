// src: str "%s:  %20.20s ent %4.4d seq %4.4d %16.16s curtime %8.3f cycle %5.3f weight %5.3f\n", "Not Found!", "No model!"; called with
//      "layer %d" for each layer that fades at client.dll:0x7ba69f. guess: names
#include "../../include/source2/predictioncopy.h"
#include "../../include/source2/resource_strong_handle.h"
#include "../../include/source2/studio_sequence.h"

class CStudioHdr;
extern const char* GetSequenceName(CStudioHdr* pstudiohdr, HSequence iSequence); // src: client.dll:0xaf03f0
extern int32_t g_nClientGeneralLogChannel;                                       // src: client.dll:0x115ac8c

// tier0 of this branch numbers its messages 1 (tier1/utlmemory.h declares the older numbering)
static const LoggingSeverity_t LOG_SEVERITY_MESSAGE = static_cast<LoggingSeverity_t>(1);

static inline const char* GetControllerSequenceName(CSkeletonAnimationController* pController, HSequence hSequence) {
    if (hSequence.m_Value == -1)
        return "Not Found!";
    const ResourceBindingBase_t* pModel = static_cast<const ResourceBindingBase_t*>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    if (!pModel || !pModel->m_pData)
        return "No model!";
    return GetSequenceName(static_cast<CStudioHdr*>(pModel->m_pData), hSequence);
}

// client.dll:0x7b91e0 (328 B)
void DebugPrintAnimationLayer(C_BaseEntity* pEntity, const char* pszLabel, int nEntIndex, CAnimationLayer* pLayer) {
    if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, LOG_SEVERITY_MESSAGE)) {
        float flCurTime = ReadClientCurTime();
        HSequence hSequence = { pLayer->m_op.m_hSequence };
        CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
        CSkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
        LoggingSystem_Log(g_nClientGeneralLogChannel, LOG_SEVERITY_MESSAGE,
                          "%s:  %20.20s ent %4.4d seq %4.4d %16.16s curtime %8.3f cycle %5.3f weight %5.3f\n", "cl", pszLabel, nEntIndex,
                          pLayer->m_op.m_hSequence, GetControllerSequenceName(pController, hSequence), flCurTime, pLayer->m_op.m_flCycle,
                          pLayer->m_op.m_flWeight.m_flValue);
    }
}
