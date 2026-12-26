// src: RTTI (.?AVCGenericFlexCycler@@ in server.dll:0x83e7c0, 163 B);
//      str ("TOGGLE_SEQUENCES" in mode table server.dll:0xf1ba00);
//      schema (work/schemas/server.dll.json: CGenericFlexCycler::m_nTestIndex +0x2884, m_hBaseSequence +0x28b0).
//      guess: method name ToggleSequencesThink.
#include "include/CGenericFlexCycler.h"

// server.dll:0x83e7c0 (163 B)
void CGenericFlexCycler::ToggleSequencesThink() {
    HSequence hSequence = m_hBaseSequence[m_nTestIndex & 1];
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pCtrl = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    pCtrl->SetSequence(hSequence, 1);
    ++m_nTestIndex;
    Entity_SetNextThink(this, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 1.0f, ThinkContextToken(0x266253aeu));
}
