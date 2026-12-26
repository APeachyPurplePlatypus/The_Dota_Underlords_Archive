// src: guess - class destructor releasing two CUtlVectors and an std::string
// client.dll:0x6be680 (277 B, build 552) - guess: StdStrTwoVecDtor::~StdStrTwoVecDtor

#include <stddef.h>
#include <stdint.h>
#include <string>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

template <class T>
struct SvUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~SvUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T>
struct SvUtlVector {
    int m_Size;                // +0x00
    SvUtlMemory<T> m_Memory;   // +0x08

    ~SvUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(SvUtlVector<void*>) == 0x18, "SvUtlVector");

struct StdStrTwoVecDtor {
    uint64_t m_nField00;        // +0x00
    std::string m_Str08;        // +0x08..+0x27
    uint64_t m_nField28;        // +0x28
    SvUtlVector<void*> m_Vec30; // +0x30..+0x47
    SvUtlVector<void*> m_Vec48; // +0x48..+0x5f

    ~StdStrTwoVecDtor();
};
static_assert(offsetof(StdStrTwoVecDtor, m_Str08) == 0x08, "m_Str08");
static_assert(offsetof(StdStrTwoVecDtor, m_Vec30) == 0x30, "m_Vec30");
static_assert(offsetof(StdStrTwoVecDtor, m_Vec48) == 0x48, "m_Vec48");

StdStrTwoVecDtor::~StdStrTwoVecDtor() {
}
