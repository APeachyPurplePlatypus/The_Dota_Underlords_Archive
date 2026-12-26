// src: see source2/activity_to_sequence.h
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/activity_to_sequence.h"
#include "source2/interfaces/ianimationsystem.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) int RandomInt(int nMin, int nMax); // imp:vstdlib.dll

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

// server.dll:0xba0450, client.dll:0xaef560
template CUtlHash<CActivityToSequenceMapping::HashValueType, CActivityToSequenceMapping::HashFuncs,
                  CActivityToSequenceMapping::HashFuncs>::CUtlHash(int, int, int, CActivityToSequenceMapping::HashFuncs,
                                                                   CActivityToSequenceMapping::HashFuncs);

// src: element growth called by the constructor above (server.dll:0xba0450, client.dll:0xaef560):
//      CUtlVector<CUtlVector<HashValueType>>::InsertMultipleBefore server.dll:0xc5520, client.dll:0x8e500 (server 0xc5520 also carries
//      the RTTI type CUtlVector<CUtlVector<CHandle<CBaseEntity>>>, 0x433f80); CUtlVector<HashValueType>::InsertMultipleBefore
//      server.dll:0xba1dc0, client.dll:0xaf0e40.
