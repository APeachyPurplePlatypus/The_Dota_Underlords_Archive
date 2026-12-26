#pragma once
// src: imp:tier0.dll!g_pMemAlloc & Source 2 tier0 IMemAlloc vtable (verified across work/protos/tier0_new.h, CLZSS::Compress, CGameSystemReallocatingFactory, Panorama UI events)

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "tier0_memalloc_iface.h" // class IMemAlloc, g_pMemAlloc

#ifndef SOURCE2_NO_GLOBAL_NEW
inline void* __CRTDECL operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void* __CRTDECL operator new(size_t nSize, const ::std::nothrow_t&) noexcept {
    return g_pMemAlloc->Alloc(nSize);
}

inline void* __CRTDECL operator new[](size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void* __CRTDECL operator new[](size_t nSize, const ::std::nothrow_t&) noexcept {
    return g_pMemAlloc->Alloc(nSize);
}

#ifndef SOURCE2_NO_GLOBAL_DELETE
inline void __CRTDECL operator delete(void* pMem) noexcept {
    if (pMem) {
        g_pMemAlloc->Free(pMem);
    }
}

inline void __CRTDECL operator delete(void* pMem, size_t) noexcept {
    if (pMem) {
        g_pMemAlloc->Free(pMem);
    }
}

inline void __CRTDECL operator delete[](void* pMem) noexcept {
    if (pMem) {
        g_pMemAlloc->Free(pMem);
    }
}

inline void __CRTDECL operator delete[](void* pMem, size_t) noexcept {
    if (pMem) {
        g_pMemAlloc->Free(pMem);
    }
}
#endif
#endif
