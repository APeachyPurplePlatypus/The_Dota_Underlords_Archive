// Activities of the sequences of a model: the SDK's animation.cpp on the Source 2 sequence interface.
// src: public Source SDK 2013 game/shared/animation.cpp (SetActivityForSequence, LookupActivity, GetSequenceActivityName);
//      server.dll:0xc788e0 "Bad sequence in GetSequenceActivityName() for model '%s'!\n"
#include "source2/studio_animation.h"
#include "source2/interfaces/ianimationsystem.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);                       // imp:tier0.dll!Msg
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);    // imp:tier0.dll!V_stricmp_fast

// SDK animation.cpp
const char* GetSequenceActivityName(CStudioHdr* pstudiohdr, HSequence iSequence) {
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence)) {
        if (pstudiohdr) {
            Msg("Bad sequence in GetSequenceActivityName() for model '%s'!\n", pstudiohdr->pszName());
        }
        return "Unknown";
    }
    return pstudiohdr->pSeqdesc(iSequence)->GetActivityName(0);
}

inline int ActivityList_IndexForName(const char* pszActivityName) { // SDK name
    return g_pAnimationSystem ? g_pAnimationSystem->LookupActivity(pszActivityName) : -1;
}

inline int ActivityList_RegisterPrivateActivity(const char* pszActivityName) { // SDK name
    return g_pAnimationSystem ? g_pAnimationSystem->LookupActivityId(pszActivityName) : -1;
}

// SDK animation.cpp. server.dll:0xba28c0
void SetActivityForSequence(CStudioHdr* pstudiohdr, HSequence i) {
    ISequence& seqdesc = *pstudiohdr->pSeqdesc(i);
    seqdesc.SetFlag(STUDIO_ACTIVITY);

    const char* pszActivityName = GetSequenceActivityName(pstudiohdr, i);
    if (pszActivityName[0] != '\0') {
        int iActivityIndex = ActivityList_IndexForName(pszActivityName);
        if (iActivityIndex == -1) {
            // Allow this activity's name to be registered as a private one
            seqdesc.SetActivity(ActivityList_RegisterPrivateActivity(pszActivityName));
        } else {
            seqdesc.SetActivity(iActivityIndex);
        }
    }
}

// SDK animation.cpp: the activity of the first sequence with that activity name. server.dll:0xba1f10
int LookupActivity(CStudioHdr* pstudiohdr, const char* label) {
    if (!pstudiohdr) {
        return 0;
    }

    for (HSequence i = pstudiohdr->GetFirstSequence(); i.m_Value != -1; i = pstudiohdr->GetNextSequence(i)) {
        ISequence* seqdesc = pstudiohdr->pSeqdesc(i);
        if (V_stricmp_fast(seqdesc->GetActivityName(0), label) == 0) {
            if (!seqdesc->IsFlagSet(STUDIO_ACTIVITY)) {
                SetActivityForSequence(pstudiohdr, i);
            }
            return seqdesc->GetActivity(0);
        }
    }
    return -1;
}
