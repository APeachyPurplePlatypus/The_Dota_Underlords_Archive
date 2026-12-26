#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlleanvector.h` (Source 2 tier1 CUtlLeanVector)
// The non-fixed CUtlLeanVectorBase / CUtlLeanVectorImpl subset of work/include/source2/tier1/utlleanvector.h.
// Differs from the shared copy only in CUtlLeanVectorBase::Base(), which here uses the early-return form the shipped
// client.dll:0x8f9a0 / 0x8fad0 bytes need (see work/notes/FOR_AGY.md). Do not include both headers in one file.

#define TIER1_PLACEMENT_NEW
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/tier1/utlmemory.h"
#include <limits>
#include <type_traits>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

template <class I>
__declspec(noinline) // noinline: shipped calls out-of-line max helper (server.dll:0x0b3b20 / client.dll:0x08f4e0)
I LeanVectorMaxAlloc() {
    return std::numeric_limits<I>::max();
}

template <class T, class I = short>
class CUtlLeanVectorBase {
public:
    I m_nCount;
    I m_nAllocated;
    T* m_pElements;

    T* Base() {
        if (m_nAllocated == 0)
            return nullptr;
        return m_pElements;
    }

    void EnsureCapacity(int nCapacity, bool bForceExact = false);
};

template <class BaseClass, class T, class I = short>
class CUtlLeanVectorImpl : public BaseClass {
public:
    T* AddToTailGetPtr() {
        I nOldCount = this->m_nCount;
        if (nOldCount >= std::numeric_limits<I>::max()) {
            Msg("%s allocation count overflow( %llu >= %llu )\n",
                __FUNCTION__, (uint64_t)(int64_t)nOldCount, (uint64_t)(int64_t)LeanVectorMaxAlloc<I>());
            UTL_ERROR(TIER1_PATH "utlleanvector.h", 0x26d, __FUNCTION__, "%s allocation count overflow", __FUNCTION__);
        }
        this->EnsureCapacity(nOldCount + 1, false);
        T* pElem = this->Base() + nOldCount;
        Construct(pElem);
        ++this->m_nCount;
        return pElem;
    }

    I AddToTail(const T& src) {
        T* p = AddToTailGetPtr();
        *p = src;
        return this->m_nCount - 1;
    }

    I AddToTail() {
        AddToTailGetPtr();
        return this->m_nCount - 1;
    }
};

