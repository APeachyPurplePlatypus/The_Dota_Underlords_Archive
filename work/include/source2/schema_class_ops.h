#pragma once
// src: Source 2 schema system CSchemaClassBinding ops dispatcher template (host.dll:0x1eeb50..0x1f0340, server.dll, client.dll)

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "tier0_memalloc.h"

struct CSchemaClassBinding;
void* SchemaGetClassBinding(CSchemaClassBinding* pBinding);
void SchemaFreeSized(void* pMem, size_t nSize);
void* SchemaAllocOutOfLine(size_t nSize);

template <typename T>
struct SchemaClassBindingStorage {
    static CSchemaClassBinding s_Binding;
};

template <typename T>
struct SchemaClassBindingPtrStorage {
    static CSchemaClassBinding* s_pBinding;
};

template <typename T>
void* SchemaClassBindingOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return new T;
    case 3:
        static_cast<T*>(pDst)->~T();
        SchemaFreeSized(pDst, sizeof(T));
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

template <typename T>
void* SchemaClassBindingOpsPoly(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return new T;
    case 3:
        static_cast<T*>(pDst)->~T();
        SchemaFreeSized(pDst, sizeof(T));
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->GetSchemaBinding();
    }
    return nullptr;
}

template <typename T>
void* SchemaClassBindingOpsPolyVirtualDtor(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return new T;
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->GetSchemaBinding();
    }
    return nullptr;
}

template <typename T>
void* SchemaClassBindingOpsPolyNullCheck(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return new T;
    case 3:
        if (pDst) {
            static_cast<T*>(pDst)->~T();
            SchemaFreeSized(pDst, sizeof(T));
        }
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->GetSchemaBinding();
    }
    return nullptr;
}

template <typename T>
void* SchemaClassBindingOpsEntity2(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2: {
        void* pMem = SchemaAllocOutOfLine(sizeof(T));
        return pMem ? ::new (pMem) T : nullptr;
    }
    case 3:
        static_cast<T*>(pDst)->~T();
        SchemaFreeSized(pDst, sizeof(T));
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(SchemaClassBindingPtrStorage<T>::s_pBinding);
    }
    return nullptr;
}
