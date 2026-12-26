#pragma once
// A CUtlVector that starts in an in-place buffer and can be passed to functions that take a CUtlVector.
// src: client.dll:0x673464..0x6734a6 (count, null pointer, MAX_SIZE, 0x80000000; then the alignment of the vector object is checked and
//      the pointer is set to the buffer behind the vector) and 0x6734f6..0x673549 (the destructor is the one of CUtlVector: two
//      CUtlMemory::Purge calls that test only the external flags, unlike CUtlMemoryFixedGrowable::Purge).
// guess: name, after CUtlVectorFixedGrowableCompat of the later public SDK ("derived from CUtlVector so it can be passed as arguments")
#include "utlvector.h"

template <class T, size_t MAX_SIZE>
class CUtlVectorFixedGrowableCompat : public CUtlVector<T> {
public:
    CUtlVectorFixedGrowableCompat() {
        this->m_Memory.SetExternalBuffer(static_cast<const T*>(nullptr), MAX_SIZE);
        if ((reinterpret_cast<uintptr_t>(this) & (alignof(T) - 1)) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
        this->m_Memory.m_pMemory = reinterpret_cast<T*>(m_FixedMemory);
    }

private:
    alignas(T) uint8_t m_FixedMemory[MAX_SIZE * sizeof(T)];
};
static_assert(sizeof(CUtlVectorFixedGrowableCompat<void*, 32>) == 0x118, "CUtlVectorFixedGrowableCompat<void*, 32> size");
