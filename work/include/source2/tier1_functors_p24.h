#pragma once
// src: public/tier1/functors.h (CFunctorRefCounted via frozen tier1/functor_refcounted.h);
//      verified against client.dll:0xc149e0 (61 B, exact-refs), 0xc14a20 (60 B, exact-refs).
// Standalone Source 2 Tier1 CFunctor::Invoke thunks
// (reads frozen tier1/functor_refcounted.h 100% read-only; zero shadow structs, zero pad virtuals).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/functor_refcounted.h"

class CFunctorInvokePtrMid : public CFunctorRefCounted {
public:
    typedef void (*Fn)(void*, int32_t, int32_t, int32_t, int32_t, void*, int32_t, int32_t);
    Fn m_pfn;      // +0x20
    void* m_pObj;  // +0x28
    int32_t m_a1;  // +0x30
    int32_t m_a2;  // +0x34
    int32_t m_a3;  // +0x38
    int32_t m_a4;  // +0x3c
    void* m_p5;    // +0x40
    int32_t m_a6;  // +0x48
    int32_t m_a7;  // +0x4c

    void Invoke() override; // client.dll:0xc149e0 (61 B, exact-refs)
};
static_assert(offsetof(CFunctorInvokePtrMid, m_pfn) == 0x20, "CFunctorInvokePtrMid::m_pfn");
static_assert(offsetof(CFunctorInvokePtrMid, m_a7) == 0x4c, "CFunctorInvokePtrMid::m_a7");

class CFunctorInvokePtrFirst : public CFunctorRefCounted {
public:
    typedef void (*Fn)(void*, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    Fn m_pfn;      // +0x20
    void* m_pObj;  // +0x28
    void* m_p1;    // +0x30
    int32_t m_a2;  // +0x38
    int32_t m_a3;  // +0x3c
    int32_t m_a4;  // +0x40
    int32_t m_a5;  // +0x44
    int32_t m_a6;  // +0x48
    int32_t m_a7;  // +0x4c

    void Invoke() override; // client.dll:0xc14a20 (60 B, exact-refs)
};
static_assert(offsetof(CFunctorInvokePtrFirst, m_pfn) == 0x20, "CFunctorInvokePtrFirst::m_pfn");
static_assert(offsetof(CFunctorInvokePtrFirst, m_a7) == 0x4c, "CFunctorInvokePtrFirst::m_a7");
