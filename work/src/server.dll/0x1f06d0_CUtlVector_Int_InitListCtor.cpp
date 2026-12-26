// src: str (C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h),
//      disasm (server.dll:0x1f06d0..0x1f0808, 312 B multi-chunk chained function,
//      called by all 9 CDAC_GM_* game modes with std::initializer_list<int32_t>, e.g. 0x210090, 0x1d7e50).
#include <initializer_list>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    CUtlVector(std::initializer_list<T> list);

    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }

    int AddToTail(const T& src) {
        int elem = m_Size;
        if (elem == m_Memory.NumAllocated()) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        CopyConstruct(&m_Memory[elem], src);
        return elem;
    }

    int m_Size;
    A m_Memory;
};

template <class T, class A>
CUtlVector<T, A>::CUtlVector(std::initializer_list<T> list)
    : m_Size(0), m_Memory()
{
    EnsureCapacity(static_cast<int>(list.size()));
    for (const T& val : list) {
        AddToTail(val);
    }
}

template CUtlVector<int32_t>::CUtlVector(std::initializer_list<int32_t>);
