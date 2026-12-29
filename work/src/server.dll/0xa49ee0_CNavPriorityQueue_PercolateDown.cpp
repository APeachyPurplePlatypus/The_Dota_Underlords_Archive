// src: str (g_pTheNavMesh at server.dll:0x1259f68, CNavArea+0x80 open-list heap index);
//      verified against server.dll:0xa49ee0 (377 B, 3 chunks); sibling of 0xa4a060 (PercolateUp).
// guess: name CUtlPriorityQueueIndexed<NavOpenListEntry_t>::PercolateDown.

#include <stdint.h>

#include "source2/navlib_volumes.h"
#include "source2/tier1/utlvector.h"

extern CNavMesh* g_pTheNavMesh;

struct NavAreaRef_t {
    CNavArea* m_pArea;    // +0x00
    CNavMesh* m_pNavMesh; // +0x08

    NavAreaRef_t() : m_pArea(nullptr), m_pNavMesh(nullptr) {}

    CNavArea* Get() const {
        return (m_pNavMesh == g_pTheNavMesh) ? m_pArea : nullptr;
    }
};

struct NavOpenListEntry_t {
    NavAreaRef_t m_hArea; // +0x00..+0x10
    uint64_t m_nKey;      // +0x10
    int32_t m_nOrder;     // +0x18

    NavOpenListEntry_t() : m_hArea(), m_nKey(0), m_nOrder(0) {}
};
static_assert(sizeof(NavOpenListEntry_t) == 0x20, "NavOpenListEntry_t size");

struct NavOpenListSetIndex_t {
    static void SetIndex(NavOpenListEntry_t& elem, int index) {
        elem.m_hArea.Get()->m_nPlace = static_cast<uint32_t>(index);
    }
};

template <class T, class L = bool (*)(T const&, T const&), class SetIndexFunc = NavOpenListSetIndex_t>
class CUtlPriorityQueueIndexed {
public:
    typedef L LessFunc_t;

    void Swap(int index1, int index2) {
        T tmp = m_heap[index2];
        m_heap[index2] = m_heap[index1];
        m_heap[index1] = tmp;
        SetIndexFunc::SetIndex(m_heap[index2], index2);
        SetIndexFunc::SetIndex(m_heap[index1], index1);
    }

    static bool IsLess(LessFunc_t lessFunc, T const& left, T const& right) {
        return lessFunc(left, right);
    }

    int PercolateDown(int index);

    CUtlVector<T> m_heap;
    LessFunc_t m_LessFunc;
};

// server.dll:0xa49ee0 (377 B)
template <class T, class L, class SetIndexFunc>
int CUtlPriorityQueueIndexed<T, L, SetIndexFunc>::PercolateDown(int index) {
    int count = m_heap.Count();
    int half = count / 2;
    int largest = index;
    while (index < half) {
        int child = 2 * index + 1;
        if (child < count && IsLess(m_LessFunc, m_heap[index], m_heap[child])) {
            largest = child;
        }
        ++child;
        if (child < count && IsLess(m_LessFunc, m_heap[largest], m_heap[child])) {
            largest = child;
        }
        if (largest == index)
            break;
        Swap(largest, index);
        index = largest;
    }
    return index;
}

template int CUtlPriorityQueueIndexed<NavOpenListEntry_t>::PercolateDown(int);
