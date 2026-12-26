// src: str (C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h),
//      disasm (server.dll:0x1dd510..0x1dd691, 385 B, 3 CHAININFO chunks);
//      CUtlVector<T>::CUtlVector(std::initializer_list<T>) for 20-byte POD element (same pattern as 0x1f06d0).

#include <initializer_list>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

struct DACInitElem20_t {
    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
    uint32_t m_nField3;
    uint32_t m_nField4;
};

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    CUtlVector(std::initializer_list<T> list);

    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }

    int AddToTail(const T& src)
    {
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

template CUtlVector<DACInitElem20_t>::CUtlVector(std::initializer_list<DACInitElem20_t>);
