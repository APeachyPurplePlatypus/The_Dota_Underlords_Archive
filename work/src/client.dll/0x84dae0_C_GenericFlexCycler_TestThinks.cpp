// src: class C_GenericFlexCycler (schema); think functions registered at client.dll:0x84cc84 and 0x84cdc7
#include "../../include/source2/client_generic_flex_cycler.h"

// The think context is passed as its string token; the text is not in the module. guess: name of the constant
enum { FLEX_CYCLER_TEST_THINK_CONTEXT = 0x266253ae };
void ClientSetNextThink(C_BaseEntity* pEntity, float flThinkTime, uint32_t nContextToken); // src: client.dll:0x25bd40

// client.dll:0x84dae0 (163 B)
void C_GenericFlexCycler::AlternateSequenceThink() {
    HSequence hSequence = m_hBaseSequence[m_nTestIndex & 1];
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    (pSkeleton ? pSkeleton->m_pAnimationController : nullptr)->SetSequence(hSequence, 1);
    ++m_nTestIndex;
    ClientSetNextThink(this, ReadClientCurTime() + 1.0f, FLEX_CYCLER_TEST_THINK_CONTEXT);
}

// client.dll:0x84e180 (101 B)
void C_GenericFlexCycler::AdvanceTestThink() {
    ++m_nTestIndex;
    ClientSetNextThink(this, ReadClientCurTime() + 1.5f, FLEX_CYCLER_TEST_THINK_CONTEXT);
}
