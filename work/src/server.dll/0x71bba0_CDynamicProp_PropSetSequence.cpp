// CDynamicProp::PropSetSequence (server.dll:0x71bba0) and PropSetAnim (0x71b050): go to a sequence, through the transition
// graph of the model.
// src: public Source SDK game/server/props.cpp
#define GAME_DLL
#include "source2/server_devtest.h"
#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/entity_io_output.h"
#include "source2/server_animating_controller.h"
#include "source2/server_entity_think.h"
#include "source2/server_curtime.h"
#include "source2/studio_animation.h"

const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // server.dll:0xb155d0, named as in server_env_tilt.h

inline CBaseAnimatingController* GetAnimationController(const CDynamicProp* pProp) { // guess: name
    CSkeletonInstance* pSkeleton = pProp->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

inline CStudioHdr* ModelPtr(const CBaseAnimatingController* pController) {
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

// public Source SDK baseanimating.h: the accessors of the current sequence
inline HSequence GetSequence(const CDynamicProp* pProp) { return GetAnimationController(pProp)->GetSequence(); }
inline float GetCycle(const CDynamicProp* pProp) { return GetAnimationController(pProp)->m_baseLayer.m_flCycle; }
inline float GetPlaybackRate(const CDynamicProp* pProp) { return GetAnimationController(pProp)->GetPlaybackRate(); }

// public Source SDK baseanimating.cpp CBaseAnimating::GotoSequence
inline bool GotoSequence(const CDynamicProp* pProp, HSequence iCurrentSequence, float flCurrentCycle, float flCurrentRate, HSequence iGoalSequence,
                         HSequence& nNextSequence, float& flNextCycle, int& iNextDir) {
    return GotoSequence(ModelPtr(GetAnimationController(pProp)), iCurrentSequence, flCurrentCycle, flCurrentRate, iGoalSequence,
                        nNextSequence, flNextCycle, iNextDir);
}

inline CBaseAnimatingController* GetAnimationControllerForUpdate(const CDynamicProp* pProp) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pProp->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// public Source SDK baseanimating.h CBaseAnimating::SetSequence
inline void SetSequence(const CDynamicProp* pProp, HSequence hSequence) {
    GetAnimationControllerForUpdate(pProp)->SetSequence(hSequence, 0);
}

// public Source SDK baseanimating.h CBaseAnimating::LookupSequence
inline HSequence LookupSequence(const CDynamicProp* pProp, const char* pszLabel) {
    CStudioHdr* pStudioHdr = ModelPtr(GetAnimationController(pProp));
    if (!pStudioHdr)
        return HSequence(-1);
    return LookupSequence(pStudioHdr, pszLabel);
}

// public Source SDK baseentity.cpp CBaseEntity::GetNextThink
inline float GetNextThink(const CBaseEntity* pEntity) {
    if (pEntity->m_nNextThinkTick == TICK_NEVER_THINK)
        return TICK_NEVER_THINK;

    return gpGlobals->m_flTickInterval * pEntity->m_nNextThinkTick;
}

// server.dll:0x71bba0 (495 B); 2 of 9 references proven, the others masked
void CDynamicProp::PropSetSequence(HSequence hSequence) {
    m_hGoalSequence = hSequence;

    HSequence hNextSequence = -1;
    float flNextCycle;
    float flInterval = 0.1f;

    if (GotoSequence(this, GetSequence(this), GetCycle(this), GetPlaybackRate(this), m_hGoalSequence, hNextSequence, flNextCycle,
                     m_iTransitionDirection)) {
        FinishSetSequence(hNextSequence);
    }

    Entity_SetThink(this, static_cast<BASEPTR>(&CDynamicProp::AnimThink), 0.0f, ThinkContextToken(), nullptr);
    if (GetNextThink(this) <= CurTime())
        Entity_SetNextThink(this, CurTime() + flInterval, ThinkContextToken());
}

// server.dll:0x71b050 (308 B); 4 of 7 references proven, the others masked
void CDynamicProp::PropSetAnim(const char* szAnim) {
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
        m_pOutputAnimBegun.FireOutput(nullptr, this);
    } else {
        // Not available try to get default anim
        Warning("Dynamic prop %s: no sequence named:%s\n", EntityIdentityGetDebugName(m_pEntity), szAnim);
        SetSequence(this, 0);
    }
}

// server.dll:0x71b300 (325 B); public Source SDK props.cpp
void CDynamicProp::InputSetAnimationNoReset(inputdata_t& inputdata) {
    if (LookupSequence(this, InputValueString(inputdata.value)).m_Value != GetSequence(this).m_Value) {
        PropSetAnim(InputValueString(inputdata.value));
    }
}

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
extern "C" __declspec(dllimport) char* V_strnchr(const char* pStr, char c, int n);

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flCreateTime)

inline bool IsSequenceFinished(const CDynamicProp* pProp) { return GetAnimationController(pProp)->IsSequenceFinished(); }
inline void SetPlaybackRate(const CDynamicProp* pProp, float flRate) { GetAnimationControllerForUpdate(pProp)->SetPlaybackRate(flRate); }

// server.dll:0x71b450 (849 B). The value names two sequences: the one to play, and after a space the one that plays now. When the
// second is still running, or the first has begun, only the direction changes.
void CDynamicProp::InputSetAnimationTransition(inputdata_t& inputdata) {
    char szAnim[512];
    _V_strncpy(szAnim, InputValueString(inputdata.value), sizeof(szAnim));

    char* pszCurrentAnim = V_strnchr(szAnim, ' ', sizeof(szAnim));
    if (!pszCurrentAnim)
        return;
    *pszCurrentAnim = '\0';
    pszCurrentAnim++;

    if (LookupSequence(this, pszCurrentAnim).m_Value == GetSequence(this).m_Value && !IsSequenceFinished(this)) {
        float flRate = GetPlaybackRate(this);
        if (flRate > 0.0f)
            SetPlaybackRate(this, -flRate);
    } else if (LookupSequence(this, szAnim).m_Value == GetSequence(this).m_Value) {
        float flRate = GetPlaybackRate(this);
        if (flRate < 0.0f)
            SetPlaybackRate(this, -flRate);
    } else {
        PropSetAnim(szAnim);
        SetNetworkVar<CBaseEntity_NetworkVar_m_flCreateTime>(m_flCreateTime, CurTime());
        float flRate = GetPlaybackRate(this);
        if (flRate < 0.0f)
            SetPlaybackRate(this, -flRate);
    }
}
