#pragma once
// src: public Source SDK tier1/utlsortvector.h; assert records of this build name the file, the class
//      (CUtlSortVector<class CEconItemView *,class CInventoryListLess,class CUtlVector<...> >), the condition "!m_bNeedsSort" and the
//      lines 172 (Insert, server.dll:0xf96708), 200 (InsertIfNotFound, server.dll:0xc719b0), 263 (Find, server.dll:0xc71b00) and
//      317 (FindLessOrEqual, server.dll:0xf95a00).
#include "../tier0/dbg.h"
#include "utlvector.h"

#define UTLSORTVECTOR_ASSERT_SORTED(_line) \
    AssertMsgAt(!m_bNeedsSort, nullptr, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlsortvector.h", _line)

template <class T, class LessFunc, class BaseVector = CUtlVector<T> >
class CUtlSortVector : public BaseVector {
public:
    CUtlSortVector(int nGrowSize = 0, int initSize = 0) : BaseVector(nGrowSize, initSize), m_pLessContext(nullptr), m_bNeedsSort(false) {}

    // inserts (copy constructs) an element in sorted order into the list
    int Insert(const T& src);
    // inserts the element unless an equal one is in the list; returns its position either way
    int InsertIfNotFound(const T& src);
    // finds an element within the list using a binary search; returns -1 when there is no equal one
    int Find(const T& search) const;
    // finds an element within the list using a binary search; returns the last element that is not greater when there is no equal one
    int FindLessOrEqual(const T& search) const;
    int FindLessOrEqual(const T& search, bool* pFound) const;

protected:
    void* m_pLessContext; // after the base vector
    bool m_bNeedsSort;
};

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::Insert(const T& src) {
    UTLSORTVECTOR_ASSERT_SORTED(172);

    int pos = FindLessOrEqual(src) + 1;
    this->GrowVector();
    this->ShiftElementsRight(pos);
    CopyConstruct<T>(&this->Element(pos), src);
    return pos;
}

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::FindLessOrEqual(const T& src) const {
    UTLSORTVECTOR_ASSERT_SORTED(317);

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
int CUtlSortVector<T, LessFunc, BaseVector>::FindLessOrEqual(const T& src, bool* pFound) const {
    UTLSORTVECTOR_ASSERT_SORTED(317);

    LessFunc less;
    int start = 0, end = this->Count() - 1;
    while (start <= end) {
        int mid = (start + end) >> 1;
        if (less.Less(this->Element(mid), src, m_pLessContext)) {
            start = mid + 1;
        } else if (less.Less(src, this->Element(mid), m_pLessContext)) {
            end = mid - 1;
        } else {
            *pFound = true;
            return mid;
        }
    }
    *pFound = false;
    return end;
}

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::InsertIfNotFound(const T& src) {
    UTLSORTVECTOR_ASSERT_SORTED(200);

    bool bFound;
    int pos = FindLessOrEqual(src, &bFound);
    if (bFound) {
        return pos;
    }
    return this->InsertBefore(pos + 1, src);
}

template <class T, class LessFunc, class BaseVector>
int CUtlSortVector<T, LessFunc, BaseVector>::Find(const T& src) const {
    UTLSORTVECTOR_ASSERT_SORTED(263);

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
