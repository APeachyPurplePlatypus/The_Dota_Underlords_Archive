// src: public Source SDK 2013 game/server/props.cpp CDynamicProp; the server half is work/src/server.dll/0x71bba0_CDynamicProp_PropSetSequence.cpp
//      client.dll:0x6e5360 (308 B) str "Dynamic prop %s: no sequence named:%s\n", 0x6e5cc0 (495 B), 0x6e4980 (320 B)
#include "source2/client_base_animating_sequence.h"
#include "source2/client_entity_think.h"
#include "source2/client_props.h"
#include "source2/entity_io_output.h"

const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: client.dll:0xa6a7c0, named as in server_env_tilt.h
void Entity_SetAnimTime(C_BaseEntity* pEntity, float flAnimTime, int nFlags); // src: client.dll:0x262040 guess: name

inline CEntityIOOutput& AsOutput(CEntityIOOutputData& output) { return reinterpret_cast<CEntityIOOutput&>(output); }

void C_DynamicProp::PropSetAnim(const char* szAnim) {
    if (!szAnim)
        return;
    if (!*szAnim) {
        SetSequence(this, 0);
        return;
    }
    HSequence hSequence = LookupSequence(this, szAnim);
    // Set to the desired anim, or default anim if the desired is not present
    if (hSequence.m_Value != -1) {
        PropSetSequence(hSequence);
        // Fire 'OnAnimBegun' output
        AsOutput(m_pOutputAnimBegun).FireOutput(nullptr, this);
    } else {
        // Not available try to get default anim
        Warning("Dynamic prop %s: no sequence named:%s\n", EntityIdentityGetDebugName(m_pEntity), szAnim);
        SetSequence(this, 0);
    }
}

void C_DynamicProp::PropSetSequence(HSequence hSequence) {
    m_hGoalSequence = hSequence;
    HSequence hNextSequence = -1;
    float flNextCycle;
    float flInterval = 0.1f;
    if (GotoSequence(this, GetSequence(this), GetCycle(this), GetPlaybackRate(this), m_hGoalSequence, hNextSequence, flNextCycle,
                     m_iTransitionDirection)) {
        FinishSetSequence(hNextSequence);
    }
    Entity_SetThink(this, static_cast<ENTITYTHINKPTR>(&C_DynamicProp::AnimThink), 0.0f, CUtlStringToken(), nullptr);
    if (GetNextThink(this) <= ReadClientCurTime())
        Entity_SetNextThink(this, ReadClientCurTime() + flInterval, CUtlStringToken());
}

void C_DynamicProp::ResumeHeldAnimation() {
    if (!m_bIsHoldingAnimation)
        return;
    if (GetPlaybackRate(this) < 0.0f)
        m_iTransitionDirection = -1;
    else if (GetPlaybackRate(this) > 0.0f)
        m_iTransitionDirection = 1;
    Entity_SetAnimTime(this, ReadClientCurTime(), 3);
    SetNextClientThink(this, ReadClientCurTime() + 0.1f);
}
