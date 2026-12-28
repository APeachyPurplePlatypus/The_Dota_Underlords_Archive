// src: client.dll:0x6e5b10 (422 B); public Source SDK 2013 game/server/props.cpp CDynamicProp::FinishSetSequence
#include "source2/client_base_animating_sequence.h"
#include "source2/client_props.h"

void Entity_SetAnimTime(C_BaseEntity* pEntity, float flAnimTime, int nFlags); // src: client.dll:0x262040 guess: name
extern "C" __declspec(dllimport) float RandomFloat(float flMin, float flMax); // src: imp:vstdlib.dll!RandomFloat

void C_DynamicProp::FinishSetSequence(HSequence hSequence) {
    m_bIsHoldingAnimation = false;
    Entity_SetAnimTime(this, ReadClientCurTime(), 0);
    SetSequence(this, hSequence, 1);
    RemoveFlag(0x40000); // FL_STATICPROP
    GetAnimationControllerForUpdate(this)->SetPlaybackRate(m_iTransitionDirection > 0 ? 1.0f : -1.0f);
    if (m_bRandomizeCycle) {
        SetCycle(this, RandomFloat(0.0f, 1.0f));
        m_bRandomizeCycle = false;
    } else {
        SetCycle(this, m_iTransitionDirection > 0 ? 0.0f : 0.999f);
    }
}
