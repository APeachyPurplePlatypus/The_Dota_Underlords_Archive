// src: guess - CUtlPriorityQueue<uint64_t>::Insert (server.dll:0x958a40, client.dll:0x89a350)
#include <cstdint>
#include "source2/tier1/utlvector.h"

template <class T>
class CUtlPriorityQueueHost {
public:
    uint64_t m_header[0x38 / 8];
    CUtlVector<T> m_heap;
    bool (*m_LessFunc)(const T&, const T&);

    void Insert(T element) {
        int current = m_heap.AddToTail(element);
        if (current < m_heap.Count()) {
            while (current != 0) {
                int parent = ((current + 1) / 2) - 1;
                bool (*pfnLess)(const T&, const T&) = m_LessFunc;
                if (pfnLess(m_heap[current], m_heap[parent]))
                    break;
                T tmp = m_heap[parent];
                m_heap[parent] = m_heap[current];
                m_heap[current] = tmp;
                current = parent;
            }
        }
    }
};

void ForcePQInsert(CUtlPriorityQueueHost<uint64_t>* p, uint64_t v) { p->Insert(v); }