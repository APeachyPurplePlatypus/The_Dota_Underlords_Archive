// The choice of a sequence for an activity: the SDK's animation.cpp on the Source 2 sequence interface.
// src: public Source SDK 2013 game/shared/animation.cpp (GetSequenceActivity, SelectHeaviestSequence, SelectWeightedSequence,
//      LookupSequence); SetActivityForSequence and LookupActivity are in studio_activity.cpp
#include <stdlib.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/activity_to_sequence.h"

// SDK animation.cpp. server.dll:0xba11c0
int GetSequenceActivity(CStudioHdr* pstudiohdr, HSequence sequence, int* pweight) {
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(sequence)) {
        if (pweight) {
            *pweight = 0;
        }
        return 0;
    }

    ISequence& seqdesc = *pstudiohdr->pSeqdesc(sequence);
    if (!seqdesc.IsFlagSet(STUDIO_ACTIVITY)) {
        SetActivityForSequence(pstudiohdr, sequence);
    }
    if (pweight) {
        *pweight = static_cast<int>(seqdesc.GetActivityWeight(0));
    }
    return seqdesc.GetActivity(0);
}

// SDK animation.cpp: the sequence of the activity with the largest weight. server.dll:0xba2210
HSequence SelectHeaviestSequence(CStudioHdr* pstudiohdr, int activity) {
    if (!pstudiohdr) {
        return HSequence{0};
    }

    int weight = 0;
    HSequence seq(-1);
    for (HSequence i = pstudiohdr->GetFirstSequence(); i.m_Value != -1; i = pstudiohdr->GetNextSequence(i)) {
        int iWeight = 0;
        int curActivity = GetSequenceActivity(pstudiohdr, i, &iWeight);
        if (curActivity == activity) {
            if (abs(iWeight) > weight) {
                weight = abs(iWeight);
                seq = i;
            }
        }
    }
    return seq;
}

// SDK animation.cpp. server.dll:0xba2330
HSequence SelectWeightedSequence(CStudioHdr* pstudiohdr, int activity, HSequence curSequence) {
    if (!pstudiohdr) {
        return HSequence(0);
    }
    if (pstudiohdr->GetFirstSequence().m_Value == -1) {
        return HSequence(-1);
    }
    if (pstudiohdr->GetNextSequence(HSequence(0)).m_Value == -1) { // a single sequence
        return GetSequenceActivity(pstudiohdr, HSequence(0)) == activity ? HSequence(0) : HSequence(-1);
    }
    return pstudiohdr->GetActivityToSequence()->SelectWeightedSequence(activity, curSequence);
}

// SDK animation.cpp: a sequence name, or an activity name to choose a sequence of. server.dll:0xba20a0
HSequence LookupSequence(CStudioHdr* pstudiohdr, const char* label) {
    if (!pstudiohdr) {
        return HSequence(0);
    }

    HSequence iSequence = pstudiohdr->LookupSequence(label);
    if (iSequence.m_Value != -1) {
        return iSequence;
    }

    int iActivity = LookupActivity(pstudiohdr, label);
    if (iActivity != -1) {
        return SelectWeightedSequence(pstudiohdr, iActivity);
    }
    return HSequence(-1);
}
