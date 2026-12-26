// src: str "%s:  %20.20s ent %4.4d seq %4.4d %16.16s curtime %8.3f cycle %5.3f weight %5.3f\n", "Not Found!", "No model!", "sv"; twin of
//      client.dll:0x7b91e0. guess: names
#include "source2/server_animating_controller.h"
#include "source2/resource_strong_handle.h"
#include "source2/studio_sequence.h"

class CStudioHdr;
extern const char* GetSequenceName(CStudioHdr* pstudiohdr, HSequence iSequence); // src: server.dll:0xba1370
extern int32_t g_nServerGeneralLogChannel;                                       // src: server.dll:0x127ebec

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

// server.dll:0x7f1e80 (328 B)
void DebugPrintAnimationLayer(CBaseEntity* pEntity, const char* pszLabel, int nEntIndex, CAnimationLayer* pLayer) {
    if (LoggingSystem_IsChannelEnabled(g_nServerGeneralLogChannel, LOG_SEVERITY_MESSAGE)) {
        float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        HSequence hSequence = { pLayer->m_op.m_hSequence };
        CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
        CSkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
        LoggingSystem_Log(g_nServerGeneralLogChannel, LOG_SEVERITY_MESSAGE,
                          "%s:  %20.20s ent %4.4d seq %4.4d %16.16s curtime %8.3f cycle %5.3f weight %5.3f\n", "sv", pszLabel, nEntIndex,
                          pLayer->m_op.m_hSequence, GetControllerSequenceName(pController, hSequence), flCurTime, pLayer->m_op.m_flCycle,
                          pLayer->m_op.m_flWeightValue);
    }
}
