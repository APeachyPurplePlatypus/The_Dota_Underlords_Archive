// src: client.dll:0x6e5510 (325 B), 0x6e5660 (820 B), class data description; public Source SDK 2013 game/server/props.cpp CDynamicProp::InputSetAnimation
#include <string.h>
#include "source2/client_base_animating_sequence.h"
#include "source2/client_props.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) char* V_strnchr(const char* pStr, char c, int n); // src: imp:tier0.dll!V_strnchr
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

void C_DynamicProp::InputSetAnimation(inputdata_t& inputdata) {
    if (LookupSequence(this, inputdata.value.ToString()).m_Value != GetSequence(this).m_Value)
        PropSetAnim(inputdata.value.ToString());
}

// The value names two sequences, "to from": when the second one plays, it runs backwards; when the first one plays already, it runs forwards.
void C_DynamicProp::InputSetAnimationTransition(inputdata_t& inputdata) {
    char szAnim[512];
    _V_strncpy(szAnim, inputdata.value.ToString(), sizeof(szAnim));
    char* pszFrom = V_strnchr(szAnim, ' ', sizeof(szAnim));
    if (!pszFrom)
        return;
    *pszFrom = 0;
    if (LookupSequence(this, pszFrom + 1).m_Value == GetSequence(this).m_Value && !GetAnimationController(this)->IsSequenceFinished()) {
        float flPlaybackRate = GetPlaybackRate(this);
        if (flPlaybackRate > 0.0f)
            GetAnimationControllerForUpdate(this)->SetPlaybackRate(-flPlaybackRate);
    } else if (LookupSequence(this, szAnim).m_Value == GetSequence(this).m_Value) {
        float flPlaybackRate = GetPlaybackRate(this);
        if (flPlaybackRate < 0.0f)
            GetAnimationControllerForUpdate(this)->SetPlaybackRate(-flPlaybackRate);
    } else {
        PropSetAnim(szAnim);
        float flTime = ReadClientCurTime();
        if (m_flCreateTime != flTime)
            m_flCreateTime = flTime;
        float flPlaybackRate = GetPlaybackRate(this);
        if (flPlaybackRate < 0.0f)
            GetAnimationControllerForUpdate(this)->SetPlaybackRate(-flPlaybackRate);
    }
}
