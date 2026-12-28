// Activities of the sequences of a model: the SDK's animation.cpp on the Source 2 sequence interface.
// src: public Source SDK 2013 game/shared/animation.cpp (SetActivityForSequence, LookupActivity, GetSequenceActivityName,
//      CActivityToSequenceMapping::Initialize);
//      server.dll:0xc788e0 "Bad sequence in GetSequenceActivityName() for model '%s'!\n"
#define SOURCE2_NO_GLOBAL_NEW
#include <malloc.h>
#include <string.h>

#include "source2/activity_to_sequence.h"
#include "source2/interfaces/ianimationsystem.h"

#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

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

// src: server.dll:0xba1630 evaluates pSeq->GetActivityWeight(0) twice per site (macro-expanded abs)
#define ACT_WEIGHT_ABS(x) ((x) >= 0.0f ? (x) : -(x))

// SDK animation.cpp: CActivityToSequenceMapping::Initialize. server.dll:0xba1630, client.dll:0xaf06b0 (1575 B)
// Also instantiates CUtlHash::Insert at server.dll:0xba1c60, client.dll:0xaf0ce0 (347 B).
void CActivityToSequenceMapping::Initialize() {
    if (m_pSequenceTuples != nullptr) {
        return;
    }
    if (m_pStudioHdr->GetFirstSequence().m_Value == -1) {
        return;
    }

    bool bFoundAny = false;
    for (HSequence i = m_pStudioHdr->GetFirstSequence(); i.m_Value != -1; i = m_pStudioHdr->GetNextSequence(i)) {
        ISequence* pSeq = m_pStudioHdr->pSeqdesc(i);
        if (!pSeq->IsFlagSet(STUDIO_ACTIVITY)) {
            SetActivityForSequence(m_pStudioHdr, i);
        }
        if (pSeq->GetActivity(0) >= 0) {
            bFoundAny = true;
            float flWeight = ACT_WEIGHT_ABS(pSeq->GetActivityWeight(0));
            HashValueType entry(pSeq->GetActivity(0), 0, 1, static_cast<int>(flWeight));
            UtlHashHandle_t h = m_ActToSeqHash.Find(entry);
            if (m_ActToSeqHash.IsValidHandle(h)) {
                HashValueType& existing = m_ActToSeqHash[h];
                existing.count++;
                existing.totalWeight = static_cast<int>(existing.totalWeight + ACT_WEIGHT_ABS(pSeq->GetActivityWeight(0)));
            } else {
                m_ActToSeqHash.Insert(entry);
            }
        }
    }

    if (!bFoundAny) {
        return;
    }

    int total = 0;
    int maxActivity = 0;
    for (UtlHashHandle_t h = m_ActToSeqHash.GetFirstHandle(); m_ActToSeqHash.IsValidHandle(h); h = m_ActToSeqHash.GetNextHandle(h)) {
        HashValueType& entry = m_ActToSeqHash[h];
        entry.startingIdx = total;
        total += entry.count;
        maxActivity = (maxActivity > entry.activityIdx) ? maxActivity : entry.activityIdx;
    }

    SequenceTuple* pTuples = new SequenceTuple[total];
    m_pSequenceTuples = pTuples;
    m_iSequenceTuplesCount = total;

    unsigned int allocSize = ((maxActivity + 1) * static_cast<unsigned int>(sizeof(int)) + 15u) & ~15u;
    int* pCounts = static_cast<int*>(stackalloc(allocSize));
    memset(pCounts, 0, allocSize);

    for (HSequence i = m_pStudioHdr->GetFirstSequence(); i.m_Value != -1; i = m_pStudioHdr->GetNextSequence(i)) {
        ISequence* pSeq = m_pStudioHdr->pSeqdesc(i);
        int act = pSeq->GetActivity(0);
        if (act >= 0) {
            UtlHashHandle_t h = m_ActToSeqHash.Find(HashValueType(act, 0, 0, 0));
            HashValueType& actData = m_ActToSeqHash[h];
            int curIdx = pCounts[act];
            (pTuples + actData.startingIdx + curIdx)->seqnum = i;
            (pTuples + actData.startingIdx + curIdx)->weight = static_cast<int>(ACT_WEIGHT_ABS(pSeq->GetActivityWeight(0)));
            if ((pTuples + actData.startingIdx + curIdx)->weight == 0) {
                (pTuples + actData.startingIdx + curIdx)->weight = 1;
            }
            pCounts[act] = curIdx + 1;
        }
    }
}
