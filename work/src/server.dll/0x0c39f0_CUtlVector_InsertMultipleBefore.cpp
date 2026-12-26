// src: str (`public/tier1/utlvector.h`, `CUtlVector<T>::InsertMultipleBefore(int elem, int num)`,
//            leaders server.dll @ 0x0c39f0..0x0c3b4c [348 B coalesced, 6 CHAININFO chunks] &
//            server.dll @ 0x0a1290..0x0a13d0 [320 B coalesced, 6 CHAININFO chunks])
// Reconstructed authentic Source 2 tier1 `CUtlVector<T, CUtlMemory<T, int>>::InsertMultipleBefore`
// using `CUtlMemory::Grow` (`UtlMemory_CalcNewAllocationCount` + binary backoff + `UtlMemory_Realloc`),
// `ShiftElementsRight` (`memmove`), and placement-new element construction.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bRealloc, int64_t nNewBytes, int64_t nOldBytes);

inline void* operator new(size_t, void* p) noexcept { return p; }

template <class T>
struct CUtlMemory {
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
            return;

        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && (nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                while (nNewAllocationCount < nAllocationRequested) {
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
class CUtlVector {
public:
    int m_Size;
    CUtlMemory<T> m_Memory;

    void GrowVector(int num = 1) {
        if (m_Size + num > m_Memory.m_nAllocationCount) {
            m_Memory.Grow(m_Size + num - m_Memory.m_nAllocationCount);
        }
        m_Size += num;
    }

    void ShiftElementsRight(int elem, int num = 1) {
        int numToMove = m_Size - elem - num;
        if ((numToMove > 0) && (num > 0)) {
            memmove(&m_Memory.m_pMemory[elem + num], &m_Memory.m_pMemory[elem], (size_t)numToMove * sizeof(T));
        }
    }

    int InsertMultipleBefore(int elem, int num) {
        if (num == 0)
            return elem;
        GrowVector(num);
        ShiftElementsRight(elem, num);
        for (int i = 0; i < num; ++i) {
            new (&m_Memory.m_pMemory[elem + i]) T;
        }
        return elem;
    }
};

struct ZeroElem4 { uint32_t m_v; ZeroElem4() : m_v(0) {} };
struct ZeroElem8 { uint64_t m_v; ZeroElem8() : m_v(0) {} };
struct ZeroElem12 { uint32_t m_a, m_b, m_c; ZeroElem12() : m_a(0), m_b(0), m_c(0) {} };
struct ZeroElem16 { uint64_t m_a, m_b; ZeroElem16() : m_a(0), m_b(0) {} };
struct ZeroElem24 { uint64_t m_a, m_b, m_c; ZeroElem24() : m_a(0), m_b(0), m_c(0) {} };
struct ZeroElem32 { uint64_t m_a, m_b, m_c, m_d; ZeroElem32() : m_a(0), m_b(0), m_c(0), m_d(0) {} };
struct InvalidElem4 { int32_t m_v; InvalidElem4() : m_v(-1) {} };
struct InvalidElem8 { int64_t m_v; InvalidElem8() : m_v(-1) {} };
struct HandleTriplet12 {
    int32_t m_nFirst;
    int32_t m_nSecond;
    int32_t m_nCount;
    HandleTriplet12() : m_nFirst(-1), m_nSecond(-1), m_nCount(1) {}
};
struct Trivial12 { uint32_t m_a, m_b, m_c; };
struct Trivial16 { uint64_t m_a, m_b; };
struct Trivial20 { uint32_t m_a, m_b, m_c, m_d, m_e; };
struct Trivial24 { uint64_t m_a, m_b, m_c; };
struct Trivial32 { uint64_t m_a, m_b, m_c, m_d; };
struct Trivial40 { uint64_t m_a, m_b, m_c, m_d, m_e; };
struct Trivial48 { uint64_t m_a, m_b, m_c, m_d, m_e, m_f; };
struct Trivial64 { uint64_t m_a, m_b, m_c, m_d, m_e, m_f, m_g, m_h; };

struct OolCtor8 { uint64_t m_v; OolCtor8(); };
struct OolCtor12 { uint32_t m_a, m_b, m_c; OolCtor12(); };
struct OolCtor16 { uint64_t m_a, m_b; OolCtor16(); };
struct OolCtor24 { uint64_t m_a, m_b, m_c; OolCtor24(); };
struct OolCtor32 { uint64_t m_a, m_b, m_c, m_d; OolCtor32(); };
struct OolCtor40 { uint64_t m_a, m_b, m_c, m_d, m_e; OolCtor40(); };
struct OolCtor48 { uint64_t m_a, m_b, m_c, m_d, m_e, m_f; OolCtor48(); };
struct OolCtor56 { uint64_t m_a, m_b, m_c, m_d, m_e, m_f, m_g; OolCtor56(); };
struct OolCtor64 { uint64_t m_a, m_b, m_c, m_d, m_e, m_f, m_g, m_h; OolCtor64(); };

#define INST_IMB(T) template int CUtlVector<T>::InsertMultipleBefore(int, int);

INST_IMB(uint8_t)
INST_IMB(uint16_t)
INST_IMB(uint32_t)
INST_IMB(uint64_t)
INST_IMB(Trivial12)
INST_IMB(Trivial16)
INST_IMB(Trivial20)
INST_IMB(Trivial24)
INST_IMB(Trivial32)
INST_IMB(Trivial40)
INST_IMB(Trivial48)
INST_IMB(Trivial64)
INST_IMB(ZeroElem4)
INST_IMB(ZeroElem8)
INST_IMB(ZeroElem12)
INST_IMB(ZeroElem16)
INST_IMB(ZeroElem24)
INST_IMB(ZeroElem32)
INST_IMB(InvalidElem4)
INST_IMB(InvalidElem8)
INST_IMB(HandleTriplet12)
INST_IMB(OolCtor8)
INST_IMB(OolCtor12)
INST_IMB(OolCtor16)
INST_IMB(OolCtor24)
INST_IMB(OolCtor32)
INST_IMB(OolCtor40)
INST_IMB(OolCtor48)
INST_IMB(OolCtor56)
INST_IMB(OolCtor64)
