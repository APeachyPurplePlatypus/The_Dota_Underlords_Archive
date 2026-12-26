// src: FUN_0x1bd6d0 (CUtlVector<T, CUtlMemory<T>>::InsertMultipleBefore)
// host.dll:0x1bd6d0..0x1bd810 (320 B across 6 CHAININFO chunks)
// Source 2 tier1 CUtlVector<T, CUtlMemory<T>> template reconstruction.

#include <stdint.h>
#include <stddef.h>
#include <string.h>

int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bRealloc, int64_t nNewBytes, int64_t nOldBytes);

inline void* operator new(size_t, void* p) noexcept { return p; }

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    int NumAllocated() const { return m_nAllocationCount; }
    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
            return;

        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

        if ((int)(I)nNewAllocationCount < nAllocationRequested) {
            if ((int)(I)nNewAllocationCount == 0 && (int)(I)(nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                if ((int)(I)nAllocationRequested != nAllocationRequested) {
                    return;
                }
                while ((int)(I)nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }

        m_pMemory = (T*)UtlMemory_Realloc(
            m_pMemory,
            (m_nGrowSize & EXTERNAL_FLAGS) == 0,
            (int64_t)nNewAllocationCount * sizeof(T),
            (int64_t)m_nAllocationCount * sizeof(T));

        if (m_nGrowSize & EXTERNAL_FLAGS) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <class T>
inline void Construct(T* pMemory) {
    ::new (pMemory) T;
}

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    T& Element(int i) { return m_Memory[i]; }

    void GrowVector(int num = 1) {
        int nNewSize = m_Size + num;
        if (nNewSize > m_Memory.NumAllocated()) {
            m_Memory.Grow(nNewSize - m_Memory.NumAllocated());
        }
        m_Size = nNewSize;
    }

    void ShiftElementsRight(int elem, int num = 1) {
        int numToMove = m_Size - elem - num;
        if ((numToMove > 0) && (num > 0)) {
            memmove(&Element(elem + num), &Element(elem), numToMove * sizeof(T));
        }
    }

    int InsertMultipleBefore(int elem, int num) {
        if (num == 0)
            return elem;

        GrowVector(num);
        ShiftElementsRight(elem, num);

        for (int i = 0; i < num; ++i) {
            Construct(&Element(elem + i));
        }
        return elem;
    }
};

struct ZeroPtr8 {
    void* m_pValue;
    ZeroPtr8() : m_pValue(nullptr) {}
};

struct ZeroPtrInt16 {
    void* m_pValue;
    int32_t m_nFlags;
    ZeroPtrInt16() : m_pValue(nullptr), m_nFlags(0) {}
};

template int CUtlVector<ZeroPtr8>::InsertMultipleBefore(int, int);
template int CUtlVector<ZeroPtrInt16>::InsertMultipleBefore(int, int);
