// src: str "CUtlSortVector<struct UtlRadixTrieCandidate_t,class CUtlSortVectorUtlRadixTrieCandidateLess,
//      class CUtlVector<struct UtlRadixTrieCandidate_t,class CUtlMemory<struct UtlRadixTrieCandidate_t,int> > >::Insert"
//      (also ::FindLessOrEqual, ::FindAndRemove, ::Find), str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlsortvector.h",
//      str "!m_bNeedsSort"; client.dll:0xbc1570 FindAndRemove (241 B, matched).
//      client.dll:0xbc12f0 Insert (546 B) is the same TU's Insert: not matched yet (register choice for the cached
//      m_Size inside the inlined GrowVector/Grow, see work/notes/client.dll-0xbc12f0.md).
// public/tier1/utlsortvector.h as in the public Source SDK (Remove(const T&) is FindAndRemove here),
// instantiated for the panorama text-input radix trie candidate list.
// Area recipe: panorama (14.29.30037, --profile valve, /fp:fast).

#include "../../include/source2/tier1/utlvector.h"
#include "include/w254_dbg_assert.h"

// guess: member names; layout from the 0x104-byte element (string then float score at +0x100)
struct UtlRadixTrieCandidate_t {
    char m_szCandidate[256];
    float m_flScore;
};
static_assert(sizeof(UtlRadixTrieCandidate_t) == 0x104, "UtlRadixTrieCandidate_t size");

// Higher score sorts first.
class CUtlSortVectorUtlRadixTrieCandidateLess {
public:
    bool Less(const UtlRadixTrieCandidate_t& lhs, const UtlRadixTrieCandidate_t& rhs, void* pCtx) {
        return lhs.m_flScore > rhs.m_flScore;
    }
};

template <class T, class LessFunc, class BaseVector = CUtlVector<T> >
class CUtlSortVector : public BaseVector {
public:
    int Insert(const T& src);
    int FindLessOrEqual(const T& search) const;
    int Find(const T& search) const;
    void FindAndRemove(const T& search);

protected:
    void* m_pLessContext;
    bool m_bNeedsSort;
};

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::Insert(const T& src) {
    Assert(!m_bNeedsSort);

    int pos = FindLessOrEqual(src) + 1;
    this->GrowVector();
    this->ShiftElementsRight(pos);
    CopyConstruct<T>(&this->Element(pos), src);
    return pos;
}

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::FindLessOrEqual(const T& src) const {
    Assert(!m_bNeedsSort);

    LessFunc less;
    int start = 0, end = this->Count() - 1;
    while (start <= end) {
        int mid = (start + end) >> 1;
        if (less.Less(this->Element(mid), src, m_pLessContext)) {
            start = mid + 1;
        } else if (less.Less(src, this->Element(mid), m_pLessContext)) {
            end = mid - 1;
        } else {
            return mid;
        }
    }
    return end;
}

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::Find(const T& src) const {
    Assert(!m_bNeedsSort);

    LessFunc less;
    int start = 0, end = this->Count() - 1;
    while (start <= end) {
        int mid = (start + end) >> 1;
        if (less.Less(this->Element(mid), src, m_pLessContext)) {
            start = mid + 1;
        } else if (less.Less(src, this->Element(mid), m_pLessContext)) {
            end = mid - 1;
        } else {
            return mid;
        }
    }
    return -1;
}

template <class T, class LessFunc, class BaseVector>
void CUtlSortVector<T, LessFunc, BaseVector>::FindAndRemove(const T& search) {
    Assert(!m_bNeedsSort);

    int pos = Find(search);
    if (pos != -1) {
        // BaseVector::Remove(pos), written out: the frozen tier1/utlvector.h does not declare CUtlVector::Remove(int)
        Destruct(&this->Element(pos));
        this->ShiftElementsLeft(pos);
        --this->m_Size;
    }
}

template class CUtlSortVector<UtlRadixTrieCandidate_t, CUtlSortVectorUtlRadixTrieCandidateLess,
                              CUtlVector<UtlRadixTrieCandidate_t, CUtlMemory<UtlRadixTrieCandidate_t, int> > >;
