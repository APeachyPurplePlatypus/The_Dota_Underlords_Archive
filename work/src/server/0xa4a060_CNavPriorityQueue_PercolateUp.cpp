// src: disasm (server.dll:0xa4a060..0xa4a156, 246 B, 3 CHAININFO chunks);
//      uses g_pTheNavMesh (server.dll:0x1259f68) and CNavArea+0x80 open-list heap index.
// src: guess - CUtlPriorityQueueIndexed<NavOpenListEntry_t>::PercolateUp.

#include <stdint.h>

#include "source2/navlib_volumes.h"
#include "source2/tier1/utlvector.h"

CNavMesh* g_pTheNavMesh = nullptr;

void SetCurrentNavMesh(CNavMesh* pMesh) {
    g_pTheNavMesh = pMesh;
}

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

    int PercolateUp(int index);

    CUtlVector<T> m_heap;
    LessFunc_t m_LessFunc;
};

// server.dll:0xa4a060 (246 B)
template <class T, class L, class SetIndexFunc>
int CUtlPriorityQueueIndexed<T, L, SetIndexFunc>::PercolateUp(int index) {
    if (index >= m_heap.Count())
        return index;

    while (index != 0) {
        int parent = ((index + 1) / 2) - 1;
        if (IsLess(m_LessFunc, m_heap[index], m_heap[parent]))
            break;
        Swap(index, parent);
        index = parent;
    }

    return index;
}

template int CUtlPriorityQueueIndexed<NavOpenListEntry_t>::PercolateUp(int);
