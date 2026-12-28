#pragma once
// src: public Source SDK tier1/utlsortvector.h; assert records of this build name the file, the class
//      (CUtlSortVector<class CEconItemView *,class CInventoryListLess,class CUtlVector<...> >), the condition "!m_bNeedsSort" and the
//      lines 172 (Insert, server.dll:0xf96708), 200 (InsertIfNotFound, server.dll:0xc719b0), 263 (Find, server.dll:0xc71b00) and
//      317 (FindLessOrEqual, server.dll:0xf95a00), 404 (FindAndRemove, client.dll:0xe60568).
#include "../tier0/dbg.h"
#include "utlvector.h"

extern "C" __declspec(dllimport) void V_qsort_s(void* pBase, size_t nNum, size_t nWidth, int (*pfnCompare)(void*, const void*, const void*), void* pContext); // src: imp:tier0.dll!V_qsort_s

#ifdef SOURCE2_NO_ASSERTS
#define UTLSORTVECTOR_ASSERT_SORTED(_line) ((void)0)
#else
#define UTLSORTVECTOR_ASSERT_SORTED(_line) \
    AssertMsgAt(!m_bNeedsSort, nullptr, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlsortvector.h", _line)
#endif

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
    // removes the element equal to the search value and keeps the order; false when there is none
    bool FindAndRemove(const T& search);

    // src: public SDK; expanded in client.dll:0x8b9877..0x8b98c5 (AsyncCaption_t::LoadFromFile_Internal)
    void RedoSort(bool bForceSort = false);

protected:
    // src: public SDK tier1/utlsortvector.h (Dota branch)
    struct QSortContext_t {
        void* m_pLessContext;
        LessFunc* m_pLessFunc;
    };
    // src: client.dll:0x8bca90 (the instance of CaptionLookup_t)
    static int CompareHelper(void* pContext, const T* lhs, const T* rhs) {
        QSortContext_t* pSortContext = reinterpret_cast<QSortContext_t*>(pContext);
        if (pSortContext->m_pLessFunc->Less(*lhs, *rhs, pSortContext->m_pLessContext))
            return -1;
        if (pSortContext->m_pLessFunc->Less(*rhs, *lhs, pSortContext->m_pLessContext))
            return 1;
        return 0;
    }
    void QuickSort(LessFunc& less);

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

template <class T, class LessFunc, class BaseVector>
void CUtlSortVector<T, LessFunc, BaseVector>::QuickSort(LessFunc& less) {
    typedef int(__cdecl * QSortCompareFunc_t)(void* pContext, const void* lhs, const void* rhs);
    if (this->Count() > 1) {
        QSortContext_t context;
        context.m_pLessContext = m_pLessContext;
        context.m_pLessFunc = &less;
        V_qsort_s(this->Base(), this->Count(), sizeof(T), reinterpret_cast<QSortCompareFunc_t>(&CUtlSortVector<T, LessFunc, BaseVector>::CompareHelper), &context);
    }
}

template <class T, class LessFunc, class BaseVector>
void CUtlSortVector<T, LessFunc, BaseVector>::RedoSort(bool bForceSort) {
    if (!m_bNeedsSort && !bForceSort)
        return;

    m_bNeedsSort = false;
    LessFunc less;
    QuickSort(less);
}

template <class T, class LessFunc, class BaseVector>
bool CUtlSortVector<T, LessFunc, BaseVector>::FindAndRemove(const T& src) {
    UTLSORTVECTOR_ASSERT_SORTED(404);

    int elem = Find(src);
    if (elem != -1) {
        this->Remove(elem);
        return true;
    }
    return false;
}
