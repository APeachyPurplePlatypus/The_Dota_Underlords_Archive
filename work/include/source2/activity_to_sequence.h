#pragma once
// The sequences of a model by activity. src: public Source SDK 2013 public/studio.h, CStudioHdr::CActivityToSequenceMapping
//      (names, but for the members marked "guess"); server.dll:0xba0e5a (constructor), 0xba2430, 0xba2610;
//      str "Activity %s has %d sequences with a total weight of %d!\n" (server.dll:0xc78808)
#include "studio_animation.h"
#include "tier1/generichash.h"
#include "tier1/utlhash.h"

// SDK tier1/generichash.h
inline unsigned int HashInt(const int n) { return MurmurHash2(&n, sizeof(n), 0x3501a674u); }

class CActivityToSequenceMapping {
public:
    // A tuple of a sequence and its weight, sorted by activity
    struct SequenceTuple {
        SequenceTuple() : seqnum(-1) {} // src: server.dll:0xba1a40 (new SequenceTuple[total] fills seqnum with -1)
        HSequence seqnum;
        int weight;
    };

    // The part of the tuples that belongs to one activity
    struct HashValueType {
        int activityIdx;
        int startingIdx;
        int count;
        int totalWeight;

        HashValueType() : activityIdx(-1), startingIdx(-1), count(-1), totalWeight(-1) {}
        HashValueType(int _actIdx, int _stIdx, int _ct, int _tW)
            : activityIdx(_actIdx), startingIdx(_stIdx), count(_ct), totalWeight(_tW) {}
    };

    struct HashFuncs {
        HashFuncs(int) {}
        bool operator()(const HashValueType& lhs, const HashValueType& rhs) const { return lhs.activityIdx == rhs.activityIdx; }
        unsigned int operator()(const HashValueType& item) const { return HashInt(item.activityIdx); }
    };
    typedef CUtlHash<HashValueType, HashFuncs, HashFuncs> ActivityToValueIdxHash;

    explicit CActivityToSequenceMapping(CStudioHdr* pstudiohdr)
        : m_pSequenceTuples(nullptr), m_iSequenceTuplesCount(0), m_ActToSeqHash(8, 0, 0), m_pStudioHdr(pstudiohdr) {}

    void Initialize();                                                      // src: server.dll:0xba1630
    HSequence SelectWeightedSequence(int activity, HSequence curSequence);  // src: server.dll:0xba2430
    // guess: name. The sequences of the activity whose modifiers fit best, as indices in its part of the tuples, and the sum of
    // their weights. src: server.dll:0xba05d0
    const HashValueType* FindBestSequences(int activity, CUtlSymbolTable& modifierNames, CUtlSymbol* pActivityModifiers,
                                           int iModifierCount, CUtlVector<int>& topScoring, float& flTotalWeight);

    SequenceTuple* m_pSequenceTuples;      // +0x00
    int m_iSequenceTuplesCount;            // +0x08
    ActivityToValueIdxHash m_ActToSeqHash; // +0x10
    CStudioHdr* m_pStudioHdr;              // +0x30 guess: name
};
static_assert(sizeof(CActivityToSequenceMapping) == 0x38, "CActivityToSequenceMapping size");
