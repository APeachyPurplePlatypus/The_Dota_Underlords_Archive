#pragma once
// src: server.dll:0x423930, client.dll:0x090280 (constructor); server.dll:0x4235b0, client.dll:0x08fea0 (destructor);
//      server.dll:0x402f00, client.dll:0x2c5bd0 (implicit copy assignment, called by CViewSetup::operator= at 0x402eeb).
//      The attributes of a render view and of the loop mode; each bucket keeps its first entries in place with 4-wide
//      SIMD key vectors (__m128i) and the rest in an overflow list.
// guess: bucket and entry type names
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#endif
#ifndef SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#endif
#include "mathlib/vector4d.h"
#include "mathlib_vmatrix.h"
#include "tier1/utlstring.h"

struct RenderTextureAttr_t {
    void* m_pHandle;
    int32_t m_nSlot;

    RenderTextureAttr_t& operator=(const RenderTextureAttr_t& other) {
        m_pHandle = other.m_pHandle;
        m_nSlot = other.m_nSlot;
        return *this;
    }
};
static_assert(sizeof(RenderTextureAttr_t) == 0x10, "RenderTextureAttr_t size");

struct RenderResourceParam_t {
    int32_t m_nValue;

    RenderResourceParam_t& operator=(const RenderResourceParam_t& other) {
        m_nValue = other.m_nValue;
        return *this;
    }
};
static_assert(sizeof(RenderResourceParam_t) == 0x04, "RenderResourceParam_t size");

struct RenderResourceAttr_t {
    void* m_pResource;
    RenderResourceParam_t m_aParams[4];
};
static_assert(sizeof(RenderResourceAttr_t) == 0x18, "RenderResourceAttr_t size");

template <typename T, int N>
struct CRenderAttrBucket {
    __m128i m_aKeyVecs[(N + 3) / 4];
    T m_aValues[N];
    void* m_pOverflowTail;
    void* m_pOverflowHead;

    ~CRenderAttrBucket();
};

struct CRenderMatrixAttrBucket {
    __m128i m_aKeyVecs[1];
    VMatrix m_aValues[1];
    void* m_pOverflowTail;
    void* m_pOverflowHead;

    ~CRenderMatrixAttrBucket();
};

struct CRenderStringAttrBucket {
    __m128i m_aKeyVecs[1];
    CUtlString m_aStrings[2];
    void* m_pOverflowTail;
    void* m_pOverflowHead;

    ~CRenderStringAttrBucket(); // src: server.dll:0x423840, client.dll:0x090190
};

// guess: name and members, from the constructor, destructor and implicit assignment; 8 typed attribute buckets + allocator (sizeof 0x390)
struct alignas(16) CRenderAttributes {
    CRenderAttrBucket<Vector4D, 8> m_Vec4Attrs;             // +0x000..+0x0b0
    CRenderMatrixAttrBucket m_MatrixAttrs;                  // +0x0b0..+0x110
    CRenderAttrBucket<int32_t, 12> m_ScalarAttrs;           // +0x110..+0x180
    CRenderAttrBucket<RenderTextureAttr_t, 8> m_TextureAttrs; // +0x180..+0x230
    CRenderAttrBucket<RenderTextureAttr_t, 4> m_BufferAttrs;  // +0x230..+0x290
    CRenderAttrBucket<RenderResourceAttr_t, 4> m_ResourceAttrs; // +0x290..+0x310
    CRenderAttrBucket<void*, 4> m_PointerAttrs;             // +0x310..+0x350
    CRenderStringAttrBucket m_StringAttrs;                  // +0x350..+0x380
    void* m_pAllocator;                                     // +0x380..+0x388

    CRenderAttributes();  // src: server.dll:0x423930, client.dll:0x090280
    ~CRenderAttributes(); // src: server.dll:0x4235b0, client.dll:0x08fea0
};
static_assert(offsetof(CRenderAttributes, m_MatrixAttrs) == 0x0b0, "CRenderAttributes::m_MatrixAttrs");
static_assert(offsetof(CRenderAttributes, m_ScalarAttrs) == 0x110, "CRenderAttributes::m_ScalarAttrs");
static_assert(offsetof(CRenderAttributes, m_TextureAttrs) == 0x180, "CRenderAttributes::m_TextureAttrs");
static_assert(offsetof(CRenderAttributes, m_BufferAttrs) == 0x230, "CRenderAttributes::m_BufferAttrs");
static_assert(offsetof(CRenderAttributes, m_ResourceAttrs) == 0x290, "CRenderAttributes::m_ResourceAttrs");
static_assert(offsetof(CRenderAttributes, m_PointerAttrs) == 0x310, "CRenderAttributes::m_PointerAttrs");
static_assert(offsetof(CRenderAttributes, m_StringAttrs) == 0x350, "CRenderAttributes::m_StringAttrs");
static_assert(offsetof(CRenderAttributes, m_pAllocator) == 0x380, "CRenderAttributes::m_pAllocator");
static_assert(sizeof(CRenderAttributes) == 0x390, "CRenderAttributes size");
