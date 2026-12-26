#pragma once
#include "utlvector.h"

// src: guess - CUtlMemory::Grow form at client.dll:0x1efe9c..0x1eff36.
// Like EnsureCapacity, distinguish fixed from const external buffers. Keep the
// original ownership flags through reallocation and detach external storage.
template <class T, class I>
inline void GrowUtlMemory(CUtlMemory<T, I>& memory, int num) {
    uint32_t flags = memory.m_nGrowSize & memory.EXTERNAL_FLAGS;
    if (flags & ~memory.EXTERNAL_CONST_BUFFER_MARKER)
        return;

    int requested = memory.m_nAllocationCount + num;
    int count = UtlMemory_CalcNewAllocationCount(memory.m_nAllocationCount,
        memory.m_nGrowSize & memory.GROW_MASK, requested, sizeof(T));
    if (int(I(count)) < requested) {
        if (int(I(count)) == 0 && int(I(count - 1)) >= requested)
            --count;
        else {
            if (int(I(requested)) != requested)
                return;
            while (int(I(count)) < requested)
                count = (requested + count) / 2;
        }
    }

    memory.m_pMemory = static_cast<T*>(UtlMemory_Realloc(memory.m_pMemory, flags == 0,
        int64_t(count) * sizeof(T), int64_t(memory.m_nAllocationCount) * sizeof(T)));
    if (flags)
        memory.m_nGrowSize &= memory.GROW_MASK;
    memory.m_nAllocationCount = count;
}

// src: guess - AddToTail with the above form of Grow.
template <class T>
inline int UtlVectorAddToTail(CUtlVector<T>& elements, const T& value) {
    int index = elements.Count();
    if (index == elements.m_Memory.NumAllocated())
        GrowUtlMemory(elements.m_Memory, 1);
    ++elements.m_Size;
    CopyConstruct(&elements.m_Memory[index], value);
    return index;
}

// src: guess - GrowVector and AddVectorToTail with the above form of Grow (client.dll:0xb41ba8..0xb41c84).
template <class T>
inline void GrowUtlVector(CUtlVector<T>& elements, int num) {
    int size = elements.Count() + num;
    if (size > elements.m_Memory.NumAllocated())
        GrowUtlMemory(elements.m_Memory, size - elements.m_Memory.NumAllocated());
    elements.m_Size = size;
}

template <class T>
inline int UtlVectorAddVectorToTail(CUtlVector<T>& elements, const CUtlVector<T>& source) {
    int count = source.Count();
    int base = elements.Count();
    if (count) {
        GrowUtlVector(elements, count);
        for (int i = 0; i < count; ++i)
            CopyConstruct(&elements.m_Memory[base + i], source.m_Memory[i]);
    }
    return base;
}
