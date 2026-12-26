// src: disasm / caller C_DevtestHierarchy (client.dll:0x97fc43 registers 0x980330 as context think 0x9009f053)
// guess: C_DevtestHierarchy_AnimThink (C_DevtestHierarchy is declared in frozen client_devtest_hierarchy.h)

#include "source2/client_devtest_hierarchy.h"

extern void Entity_SetNextThink(C_BaseEntity* pEnt, float flNextThinkTime, uint32_t nContextHash); // src: client.dll:0x25bd40

// client.dll:0x980330 (155 B)
void C_DevtestHierarchy_AnimThink(C_DevtestHierarchy* pSelf)
{
    pSelf->StudioFrameAdvance(0);
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pSelf->m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    pCtrl->DispatchAnimEvents(pSelf->m_flAnimTime, nullptr);
    float flCurTime = ReadClientCurTime();
    Entity_SetNextThink(pSelf, flCurTime + g_pClientGlobalVars->m_flTickInterval, 0x9009f053u);
}
