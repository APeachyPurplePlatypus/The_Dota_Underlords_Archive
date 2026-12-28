// src: see source2/activity_to_sequence.h;
//      str "scripts/activity_modifier_weights.txt", "ACTIVITY WEIGHTS", "Activity Weights keys not allocated!\n" (server.dll:0xba09d0).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/activity_to_sequence.h"
#include "source2/filesystem.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/tier1/keyvalues.h"

extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320, client.dll:0x111bc20
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) int RandomInt(int nMin, int nMax); // imp:vstdlib.dll

// guess: struct and global names; table populated from scripts/activity_modifier_weights.txt (server.dll:0xba09d0)
struct ActivityModifierWeight_t {
    CUtlSymbol m_sym; // +0x00
    int m_nWeight;    // +0x04
};
static_assert(sizeof(ActivityModifierWeight_t) == 8, "ActivityModifierWeight_t size");

static CUtlVector<ActivityModifierWeight_t> g_ActivityModifierWeights; // src: server.dll:0x1259db0
static bool g_bActivityWeightsLoaded = false;                          // src: server.dll:0x1259dc8
static bool g_bTriedLoadActivityWeights = false;                       // src: server.dll:0x1259dc9

// server.dll:0xba09d0, client.dll:0xaefae0 (583 B); guess: name
void LoadActivityModifierWeights() {
    if (g_bTriedLoadActivityWeights) {
        return;
    }
    g_bTriedLoadActivityWeights = true;

    KeyValues* pKV = new KeyValues("ACTIVITY WEIGHTS");
    if (!pKV) {
        Warning("Activity Weights keys not allocated!\n");
        return;
    }
    if (!pKV->LoadFromFile(g_pFullFileSystem, "scripts/activity_modifier_weights.txt", "MOD")) {
        pKV->deleteThis();
        return;
    }
    for (KeyValues* pSub = pKV->GetFirstSubKey(); pSub; pSub = pSub->GetNextKey()) {
        ActivityModifierWeight_t& weight = g_ActivityModifierWeights[g_ActivityModifierWeights.AddToTail()];
        weight.m_sym = g_ActivityModifiersTable.AddString(pSub->GetName());
        weight.m_nWeight = pSub->GetInt();
    }
    pKV->deleteThis();
    g_bActivityWeightsLoaded = true;
}

// guess: name; returns configured weight for modifier or default 10 (inlined in server.dll:0xba05d0;
// early return duplicates the caller's score increment across both paths in shipped codegen)
static inline int GetActivityModifierWeight(const char* pszModifier) {
    if (g_bActivityWeightsLoaded) {
        CUtlSymbol sym = g_ActivityModifiersTable.AddString(pszModifier);
        for (int w = 0; w < g_ActivityModifierWeights.Count(); ++w) {
            if (g_ActivityModifierWeights[w].m_sym == sym) {
                return g_ActivityModifierWeights[w].m_nWeight;
            }
        }
    }
    return 10;
}

// server.dll:0xba05d0, client.dll:0xaef6e0 (1016 B)
const CActivityToSequenceMapping::HashValueType* CActivityToSequenceMapping::FindBestSequences(
    int activity, CUtlSymbolTable& modifierNames, CUtlSymbol* pActivityModifiers,
    int iModifierCount, CUtlVector<int>& topScoring, float& flTotalWeight) {
    flTotalWeight = 0.0f;
    if (!m_pSequenceTuples) {
        return nullptr;
    }
    LoadActivityModifierWeights();

    UtlHashHandle_t handle = m_ActToSeqHash.Find(HashValueType(activity, 0, 0, 0));
    if (!m_ActToSeqHash.IsValidHandle(handle)) {
        return nullptr;
    }

    const HashValueType* pActData = &m_ActToSeqHash[handle];
    int top_score = -1;

    for (int i = 0; i < pActData->count; ++i) {
        const SequenceTuple* tuple = m_pSequenceTuples + pActData->startingIdx + i;
        ISequence* pSeq = m_pStudioHdr->pSeqdesc(tuple->seqnum);
        int nSeqMods = pSeq->GetNumActivityModifiers() - 1;
        int score = (nSeqMods > 0) ? -1 : 1;
        int nMatched = 0;

        for (int k = 0; k < iModifierCount; ++k) {
            for (int j = 0; j < nSeqMods; ++j) {
                const char* pszSeqMod = pSeq->GetActivityName(j + 1);
                const char* pszWantMod = modifierNames.String(pActivityModifiers[k]);
                if (V_stricmp_fast(pszSeqMod, pszWantMod) == 0) {
                    if (score == -1) {
                        score = 1;
                    }
                    score += GetActivityModifierWeight(pszWantMod);
                    ++nMatched;
                }
            }
        }

        if (nMatched == nSeqMods && score > 0) {
            if (score > top_score) {
                top_score = score;
                topScoring.RemoveAll();
                flTotalWeight = 0.0f;
            } else if (score < top_score) {
                continue;
            }
            topScoring.AddToTail(i);
            flTotalWeight += static_cast<float>(tuple->weight);
        }
    }

    return pActData;
}

// server.dll:0xba0e30
CActivityToSequenceMapping* CStudioHdr::GetActivityToSequence() {
    if (!m_pActivityToSequence) {
        m_pActivityToSequence = new CActivityToSequenceMapping(this);
        m_pActivityToSequence->Initialize();
    }
    return m_pActivityToSequence;
}

// server.dll:0xba2430, client.dll:0xaf14b0. A negative weight keeps the current sequence.
HSequence CActivityToSequenceMapping::SelectWeightedSequence(int activity, HSequence curSequence) {
    if (curSequence.m_Value != -1) {
        ISequence* sequence = m_pStudioHdr->pSeqdesc(curSequence);
        if (sequence->GetActivity(0) == activity && sequence->GetActivityWeight(0) < 0.0f) {
            return curSequence;
        }
    }

    if (m_pStudioHdr->GetNextSequence(HSequence(0)).m_Value == -1 || !m_pSequenceTuples) {
        return HSequence(-1);
    }

    UtlHashHandle_t handle = m_ActToSeqHash.Find(HashValueType(activity, 0, 0, 0));
    if (!m_ActToSeqHash.IsValidHandle(handle)) {
        return HSequence(-1);
    }

    const HashValueType& actData = m_ActToSeqHash[handle];
    if (actData.totalWeight <= 0) {
        const char* pszName = g_pAnimationSystem ? g_pAnimationSystem->GetActivityName(activity) : nullptr;
        Warning("Activity %s has %d sequences with a total weight of %d!\n", pszName, actData.count, actData.totalWeight);
        return m_pSequenceTuples[actData.startingIdx].seqnum;
    }

    int randomValue = actData.totalWeight == 1 ? 0 : RandomInt(0, actData.totalWeight - 1);
    const SequenceTuple* tuple = m_pSequenceTuples + actData.startingIdx;
    const SequenceTuple* end = tuple + actData.count;
    while (randomValue >= tuple->weight && tuple < end) {
        randomValue -= tuple->weight;
        ++tuple;
    }
    return tuple->seqnum;
}

// server.dll:0xba2610, client.dll:0xaf1690 (685 B)
HSequence SelectWeightedSequenceFromModifiers(CStudioHdr* pstudiohdr, int activity, CUtlSymbol* pActivityModifiers, int iModifierCount) {
    if (pstudiohdr->GetFirstSequence().m_Value == -1) {
        return HSequence(-1);
    }
    if (pstudiohdr->GetNextSequence(HSequence(0)).m_Value == -1) {
        // SDK animation.cpp: inlined GetSequenceActivity(pstudiohdr, HSequence(0))
        HSequence sequence(0);
        int nSeqActivity;
        if (!pstudiohdr || !pstudiohdr->IsValidSequence(sequence)) {
            nSeqActivity = 0;
        } else {
            ISequence& seqdesc = *pstudiohdr->pSeqdesc(sequence);
            if (!seqdesc.IsFlagSet(STUDIO_ACTIVITY)) {
                SetActivityForSequence(pstudiohdr, sequence);
            }
            nSeqActivity = seqdesc.GetActivity(0);
        }
        if (nSeqActivity != activity) {
            return HSequence(-1);
        }
        ISequence* pSeq = pstudiohdr->pSeqdesc(HSequence(0));
        if (!pSeq || pSeq->GetNumActivityModifiers() - 1 <= 0) {
            return HSequence(0);
        }
    }

    CActivityToSequenceMapping* pMapping = pstudiohdr->GetActivityToSequence();
    CUtlVector<int> topScoring;
    float flTotalWeight;
    const CActivityToSequenceMapping::HashValueType* pActData = pMapping->FindBestSequences(
        activity, g_ActivityModifiersTable, pActivityModifiers, iModifierCount, topScoring, flTotalWeight);

    if (topScoring.Count() == 0) {
        return HSequence(-1);
    }

    int randomValue = RandomInt(0, static_cast<int>(flTotalWeight - 1.0f));
    int idx = 0;
    const CActivityToSequenceMapping::SequenceTuple* pSeqTuple = pMapping->m_pSequenceTuples + pActData->startingIdx + topScoring[idx];
    const CActivityToSequenceMapping::SequenceTuple* end = pSeqTuple + pActData->count;
    while (randomValue >= pSeqTuple->weight && pSeqTuple < end && idx < topScoring.Count()) {
        randomValue -= pSeqTuple->weight;
        ++idx;
        pSeqTuple = pMapping->m_pSequenceTuples + pActData->startingIdx + topScoring[idx];
    }
    return pSeqTuple->seqnum;
}

// server.dll:0xba0450, client.dll:0xaef560
template CUtlHash<CActivityToSequenceMapping::HashValueType, CActivityToSequenceMapping::HashFuncs,
                  CActivityToSequenceMapping::HashFuncs>::CUtlHash(int, int, int, CActivityToSequenceMapping::HashFuncs,
                                                                   CActivityToSequenceMapping::HashFuncs);

// src: element growth called by the constructor above (server.dll:0xba0450, client.dll:0xaef560):
//      CUtlVector<CUtlVector<HashValueType>>::InsertMultipleBefore server.dll:0xc5520, client.dll:0x8e500 (server 0xc5520 also carries
//      the RTTI type CUtlVector<CUtlVector<CHandle<CBaseEntity>>>, 0x433f80); CUtlVector<HashValueType>::InsertMultipleBefore
//      server.dll:0xba1dc0, client.dll:0xaf0e40.
