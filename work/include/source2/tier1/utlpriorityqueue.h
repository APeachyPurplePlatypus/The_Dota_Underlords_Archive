#pragma once
// src: public SDK tier1/utlpriorityqueue.h shape (a CUtlVector heap followed by the less function); layout from the
//      CCoJobMgr constructor server.dll:0xbefea0 (vector zeroed at +0xa8, function pointer 0xbf43a0 stored at +0xc0)
//      and the out-of-line Insert of the JobSleeping_t instantiation server.dll:0xbf2d40.
// Insert, RemoveAtHead and PercolateDown follow public utlpriorityqueue.h.
#include "utlvector.h"

template <class T>
class CUtlPriorityQueue {
public:
    typedef bool (*LessFunc_t)(T const&, T const&);

    CUtlPriorityQueue(int growSize = 0, int initSize = 0, LessFunc_t lessfunc = 0) : m_heap(growSize, initSize), m_LessFunc(lessfunc) {}

    int Count() const { return m_heap.Count(); }
    T const& Element(int index) const { return m_heap.Element(index); }
    T const& ElementAtHead() const { return m_heap.Element(0); }
    void Insert(T const& elem); // src: server.dll:0xbf2d40 for CCoJobMgr::JobSleeping_t
    void RemoveAtHead();
    void RemoveAll() { m_heap.RemoveAll(); } // public SDK; expanded in CSoundControllerImp::SystemReset (client.dll:0x89a550)
    void InsertNoHeapify(T const& elem);
    void Swap(int index1, int index2);
    void RemoveAt(int index);
    // guess: name. The less function is a by-value argument: it is loaded before the two elements are addressed
    // (server.dll:0xbf47f8, 0xbf4917).
    static bool IsLess(LessFunc_t lessFunc, T const& left, T const& right) { return lessFunc(left, right); }
    int PercolateUp(int index);   // guess: name; returns where the element ended (server.dll:0xbf48e0)
    int PercolateDown(int index); // guess: name; returns where the element ended (server.dll:0xbf4790)

    CUtlVector<T> m_heap;
    LessFunc_t m_LessFunc;
};

// src: public SDK tier1/utlpriorityqueue.h; expanded in Insert (server.dll:0xbf2d5a..0xbf2e41)
template <class T>
inline void CUtlPriorityQueue<T>::InsertNoHeapify(T const& elem) {
    int index = m_heap.AddToTail();
    m_heap[index] = elem;
}

// src: public SDK tier1/utlpriorityqueue.h; expanded in Insert (server.dll:0xbf2ea4..0xbf2ed5)
template <class T>
inline void CUtlPriorityQueue<T>::Swap(int index1, int index2) {
    T temp = m_heap[index1];
    m_heap[index1] = m_heap[index2];
    m_heap[index2] = temp;
}

// src: public SDK tier1/utlpriorityqueue.h; server.dll:0xbf2d40 / client.dll:0xc0d9a0 (442 B)
template <class T>
void CUtlPriorityQueue<T>::Insert(T const& elem) {
    int index = m_heap.AddToTail();
    m_heap[index] = elem;
    PercolateUp(index);
}

// src: server.dll:0xbf48e0 / client.dll:0xc0f540 (203 B)
template <class T>
int CUtlPriorityQueue<T>::PercolateUp(int index) {
    if (index >= m_heap.Count())
        return index;

    while (index != 0) {
        int parent = ((index + 1) / 2) - 1;
        LessFunc_t lessFunc = m_LessFunc;
        if (lessFunc(m_heap[index], m_heap[parent]))
            break;
        Swap(parent, index);
        index = parent;
    }
    return index;
}

// src: public SDK tier1/utlpriorityqueue.h PercolateDown; server.dll:0xbf4790 / client.dll:0xc0f3f0 (335 B)
template <class T>
int CUtlPriorityQueue<T>::PercolateDown(int index) {
    int count = m_heap.Count();
    int half = count / 2;
    int larger = index;
    while (index < half) {
        int child = ((index + 1) * 2) - 1;
        if (child < count) {
            if (IsLess(m_LessFunc, m_heap[index], m_heap[child]))
                larger = child;
        }
        ++child;
        if (child < count) {
            if (IsLess(m_LessFunc, m_heap[larger], m_heap[child]))
                larger = child;
        }
        if (larger == index)
            break;
        Swap(index, larger);
        index = larger;
    }
    return index;
}

// src: public SDK tier1/utlpriorityqueue.h; expanded in CCoJobMgr::BResumeSleepingJobs (server.dll:0xbf11f3..0xbf122a)
template <class T>
inline void CUtlPriorityQueue<T>::RemoveAtHead() {
    m_heap.FastRemove(0);
    PercolateDown(0);
}

// src: public SDK tier1/utlpriorityqueue.h; expanded in CCoJobMgr::CheckForJobTimeouts (server.dll:0xbf1d5d..0xbf1dab)
template <class T>
inline void CUtlPriorityQueue<T>::RemoveAt(int index) {
    m_heap.FastRemove(index);
    int newIndex = PercolateDown(index); // the climb starts from the returned index (client.dll:0x8a0625, server.dll:0x96c325)
    if (newIndex == index)
        PercolateUp(newIndex);
}
