#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlleanvector.h` (Source 2 tier1 CUtlLeanVector)
// Verified against server.dll (0x0b3d30, 0x209de0, 0x209f10, 0x20a4d0, 0x20a600, 0x9d9d80) and
// client.dll (0x08f2a0, 0x08f3d0, 0x08f9a0, 0x08fad0, 0x5c9bf0, 0x9215d0) on MSVC 14.29.30037 --profile valve.

#define TIER1_PLACEMENT_NEW
#include "../tier0_memalloc.h"
#include "utlmemory.h"
#include <limits>
#include <type_traits>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

template <class I>
__declspec(noinline) // noinline: shipped calls out-of-line max helper (server.dll:0x0b3b20 / client.dll:0x08f4e0)
I LeanVectorMaxAlloc() {
    return std::numeric_limits<I>::max();
}

template <class T, int N, class I = short>
class CUtlLeanVectorFixedGrowableBase {
public:
    typedef typename std::make_unsigned<I>::type UnsignedI;

    struct RawElem_t {
        union {
            T m_Val;
        };
        RawElem_t() {}
        ~RawElem_t() {}
    };

    union {
        struct {
            I m_nCount;
            I m_nAllocated;
            RawElem_t m_Fixed[N];
        };
        struct {
            I m_nHeapCount;
            I m_nHeapAllocated;
            T* m_pElements;
        };
    };

    CUtlLeanVectorFixedGrowableBase() {}
    ~CUtlLeanVectorFixedGrowableBase() {}

    static const bool kIsTrivial =
        std::is_trivially_copyable<T>::value && std::is_trivially_default_constructible<T>::value;

    T* Base() {
        if (m_nAllocated == 0)
            return nullptr;
        return ((UnsignedI)m_nAllocated <= (UnsignedI)N) ? &m_Fixed[0].m_Val : m_pElements;
    }
    const T* Base() const {
        if (m_nAllocated == 0)
            return nullptr;
        return ((UnsignedI)m_nAllocated <= (UnsignedI)N) ? &m_Fixed[0].m_Val : m_pElements;
    }

    void EnsureCapacity(int nCapacity);
    void EnsureCapacity(int nCapacity, bool bForceExact);
    void FreeElements() {
        if ((UnsignedI)m_nAllocated > (UnsignedI)N) {
            g_pMemAlloc->Free(Base());
        }
        m_nAllocated = N;
    }
};

template <class T, int N, class I>
void CUtlLeanVectorFixedGrowableBase<T, N, I>::EnsureCapacity(int nCapacity) {
    if (nCapacity <= m_nAllocated)
        return;

    I nNewAllocated;
    if ((size_t)nCapacity <= (size_t)N) {
        nNewAllocated = (I)nCapacity;
    } else {
        if (nCapacity > std::numeric_limits<I>::max()) {
            Msg("%s allocation count overflow( %llu > %llu )\n",
                __FUNCTION__, (uint64_t)(int64_t)nCapacity, (uint64_t)(int64_t)LeanVectorMaxAlloc<I>());
            UTL_ERROR(TIER1_PATH "utlleanvector.h", 0x6a, __FUNCTION__, "%s allocation count overflow", __FUNCTION__);
        }
        const int kMinAlloc = ((31 + sizeof(T)) / sizeof(T)) > 2 ? (int)((31 + sizeof(T)) / sizeof(T)) : 2;
        nNewAllocated = m_nAllocated;
        do {
            if (nNewAllocated >= (std::numeric_limits<I>::max() / 2))
                nNewAllocated = std::numeric_limits<I>::max();
            else
                nNewAllocated = (nNewAllocated * 2 < kMinAlloc) ? (I)kMinAlloc : (I)(nNewAllocated * 2);
        } while (nNewAllocated < nCapacity);
    }

    if ((UnsignedI)m_nAllocated > (UnsignedI)N) {
        if (kIsTrivial) {
            m_pElements = (T*)g_pMemAlloc->Realloc(m_pElements, (size_t)nNewAllocated * sizeof(T));
        } else {
            T* pNew = (T*)g_pMemAlloc->Alloc((size_t)nNewAllocated * sizeof(T));
            T* pOld = Base();
            for (I i = 0; i < m_nCount; ++i) {
                Construct(&pNew[i]);
                pNew[i] = pOld[i];
                Destruct(&pOld[i]);
            }
            g_pMemAlloc->Free(m_pElements);
            m_pElements = pNew;
        }
    } else if ((size_t)nNewAllocated > (size_t)N) {
        T* pNew = (T*)g_pMemAlloc->Alloc((size_t)nNewAllocated * sizeof(T));
        if (kIsTrivial) {
            memcpy(pNew, Base(), (size_t)m_nCount * sizeof(T));
        } else {
            T* pOld = Base();
            for (I i = 0; i < m_nCount; ++i) {
                Construct(&pNew[i]);
                pNew[i] = pOld[i];
                Destruct(&pOld[i]);
            }
        }
        m_pElements = pNew;
    }
    m_nAllocated = nNewAllocated;
}

template <class T, int N, class I>
void CUtlLeanVectorFixedGrowableBase<T, N, I>::EnsureCapacity(int nCapacity, bool bForceExact) {
    if (nCapacity <= m_nAllocated)
        return;

    I nNewAllocated;
    if ((size_t)nCapacity <= (size_t)N) {
        nNewAllocated = (I)nCapacity;
    } else {
        if (nCapacity > std::numeric_limits<I>::max()) {
            Msg("%s allocation count overflow( %llu > %llu )\n",
                __FUNCTION__, (uint64_t)(int64_t)nCapacity, (uint64_t)(int64_t)LeanVectorMaxAlloc<I>());
            UTL_ERROR(TIER1_PATH "utlleanvector.h", 0x6a, __FUNCTION__, "%s allocation count overflow", __FUNCTION__);
        }
        if (bForceExact) {
            nNewAllocated = (I)nCapacity;
        } else {
            const int kMinAlloc = ((31 + sizeof(T)) / sizeof(T)) > 2 ? (int)((31 + sizeof(T)) / sizeof(T)) : 2;
            nNewAllocated = m_nAllocated;
            do {
                if (nNewAllocated >= (std::numeric_limits<I>::max() / 2))
                    nNewAllocated = std::numeric_limits<I>::max();
                else
                    nNewAllocated = (nNewAllocated * 2 < kMinAlloc) ? (I)kMinAlloc : (I)(nNewAllocated * 2);
            } while (nNewAllocated < nCapacity);
        }
    }

    if ((UnsignedI)m_nAllocated > (UnsignedI)N) {
        if (kIsTrivial) {
            m_pElements = (T*)g_pMemAlloc->Realloc(m_pElements, (size_t)nNewAllocated * sizeof(T));
        } else {
            T* pNew = (T*)g_pMemAlloc->Alloc((size_t)nNewAllocated * sizeof(T));
            T* pOld = Base();
            for (I i = 0; i < m_nCount; ++i) {
                Construct(&pNew[i]);
                pNew[i] = pOld[i];
                Destruct(&pOld[i]);
            }
            g_pMemAlloc->Free(m_pElements);
            m_pElements = pNew;
        }
    } else if ((size_t)nNewAllocated > (size_t)N) {
        T* pNew = (T*)g_pMemAlloc->Alloc((size_t)nNewAllocated * sizeof(T));
        if (kIsTrivial) {
            memcpy(pNew, Base(), (size_t)m_nCount * sizeof(T));
        } else {
            T* pOld = Base();
            for (I i = 0; i < m_nCount; ++i) {
                Construct(&pNew[i]);
                pNew[i] = pOld[i];
                Destruct(&pOld[i]);
            }
        }
        m_pElements = pNew;
    }
    m_nAllocated = nNewAllocated;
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
    const T* Base() const { // src: client.dll:0xa62c70..0xa62c84 (CEntityKeyValues::Serialize, element read of a const vector)
        if (m_nAllocated == 0)
            return nullptr;
        return m_pElements;
    }

    void EnsureCapacity(int nCapacity, bool bForceExact = false);
    void FreeElements() {
        if (m_nAllocated > 0) {
            g_pMemAlloc->Free(m_pElements);
            m_pElements = nullptr;
        }
        m_nAllocated = 0;
    }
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

    // src: server.dll:0xb3682f..0xb368e6, 0xb38134..0xb381e8 (both vectors of a CEntityKeyValues)
    void RemoveAll() {
        T* pElements = this->Base();
        for (I i = 0; i < this->m_nCount; ++i) {
            Destruct(&pElements[i]);
        }
        this->m_nCount = 0;
    }
    void RemoveMultipleFromTail(I nNum) {
        T* pElements = this->Base();
        for (I i = this->m_nCount - nNum; i < this->m_nCount; ++i) {
            Destruct(&pElements[i]);
        }
        this->m_nCount -= nNum;
    }
    void Purge() {
        RemoveAll();
        this->FreeElements();
    }

    // public tier1 accessors
    int Count() const { return this->m_nCount; }
    T& Element(int i) { return this->Base()[i]; }
    const T& Element(int i) const { return this->Base()[i]; }
    T& operator[](int i) { return this->Base()[i]; }
    const T& operator[](int i) const { return this->Base()[i]; }
};

// public tier1 name of the plain (heap-only) lean vector
template <class T, class I = short>
class CUtlLeanVector : public CUtlLeanVectorImpl<CUtlLeanVectorBase<T, I>, T, I> {
public:
    ~CUtlLeanVector() { this->Purge(); }
};

template <class T, int N, class I = short>
class CUtlLeanVectorFixedGrowable : public CUtlLeanVectorImpl<CUtlLeanVectorFixedGrowableBase<T, N, I>, T, I> {
public:
    typedef CUtlLeanVectorImpl<CUtlLeanVectorFixedGrowableBase<T, N, I>, T, I> BaseClass;

    ~CUtlLeanVectorFixedGrowable() { this->Purge(); }

    I AddToTail(const T& src) {
        return BaseClass::AddToTail(src);
    }
};
