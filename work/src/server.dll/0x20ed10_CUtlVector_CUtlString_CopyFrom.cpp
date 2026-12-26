// src: str (C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h),
//      disasm (server.dll:0x20ed10..0x20edd5, 197 B multi-chunk chained function,
//      calls InsertMultipleBefore 0x0a1290, CUtlString::FreeMemoryBlock 0xbdd1b0, CUtlString::operator= 0xbdc6f0).
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlstring.h"

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    int Count() const { return m_Size; }
    T& Element(int i) { return m_Memory[i]; }
    const T& Element(int i) const { return m_Memory[i]; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }

    int InsertMultipleBefore(int elem, int num);
    int AddMultipleToTail(int num) { return InsertMultipleBefore(m_Size, num); }

    void RemoveMultipleFromTail(int num) {
        for (int i = m_Size - num; i < m_Size; i++)
            Destruct(&Element(i));
        m_Size -= num;
    }

    void SetCountNonDestructively(int count) {
        int delta = count - m_Size;
        if (delta > 0)
            AddMultipleToTail(delta);
        else if (delta < 0)
            RemoveMultipleFromTail(-delta);
    }

    void CopyFrom(const CUtlVector& other);

    int m_Size;
    A m_Memory;
};

template <class T, class A>
void CUtlVector<T, A>::CopyFrom(const CUtlVector& other) {
    if (&other == this)
        return;
    int nCount = other.Count();
    SetCountNonDestructively(nCount);
    for (int i = 0; i < nCount; i++)
        (*this)[i] = other[i];
}

template void CUtlVector<CUtlString>::CopyFrom(const CUtlVector<CUtlString>&);
