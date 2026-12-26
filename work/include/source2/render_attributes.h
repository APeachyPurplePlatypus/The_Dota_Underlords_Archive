#pragma once
// src: server.dll:0x423930, client.dll:0x090280 (constructor); server.dll:0x4235b0, client.dll:0x08fea0 (destructor). The attributes of a
//      render view and of the loop mode; each bucket keeps its first entries in place and the rest in a list.
// guess: all names
#include <stddef.h>
#include <stdint.h>

struct RenderVec4Attr_t {
    float m_flValues[4];
};

struct RenderTextureAttr_t {
    void* m_pHandle;
    int32_t m_nSlot;
    int32_t m_nFlags;
};

struct RenderResourceAttr_t {
    void* m_pResource;
    int64_t m_nHandleLo;
    int64_t m_nHandleHi;
};

template <typename T, int N>
struct CRenderAttrBucket {
    uint32_t m_aKeys[N];
    T m_aValues[N];
    void* m_pOverflowTail;
    void* m_pOverflowHead;
};

struct CRenderStringAttrBucket {
    uint32_t m_aKeys[2];
    uint32_t m_aFlags[2];
    void* m_aStrings[2];
    void* m_pOverflowTail;
    void* m_pOverflowHead;
    void* m_pAllocator;
};

// guess: name and members, from the constructor and the destructor; 8 typed attribute buckets (sizeof 0x390)
struct alignas(16) CRenderAttributes {
    CRenderAttrBucket<RenderVec4Attr_t, 8> m_Vec4Attrs;         // +0x000..+0x0b0
    CRenderAttrBucket<RenderVec4Attr_t, 4> m_MatrixAttrs;       // +0x0b0..+0x110
    CRenderAttrBucket<int32_t, 12> m_ScalarAttrs;               // +0x110..+0x180
    CRenderAttrBucket<RenderTextureAttr_t, 8> m_TextureAttrs;   // +0x180..+0x230
    CRenderAttrBucket<RenderTextureAttr_t, 4> m_BufferAttrs;    // +0x230..+0x290
    CRenderAttrBucket<RenderResourceAttr_t, 4> m_ResourceAttrs; // +0x290..+0x310
    CRenderAttrBucket<void*, 4> m_PointerAttrs;                 // +0x310..+0x350
    CRenderStringAttrBucket m_StringAttrs;                      // +0x350..+0x390

    CRenderAttributes();  // src: server.dll:0x423930, client.dll:0x090280
    ~CRenderAttributes(); // src: server.dll:0x4235b0, client.dll:0x08fea0
    CRenderAttributes& operator=(const CRenderAttributes& other); // src: server.dll:0x402f00 (last call of 0x402730)
};
static_assert(sizeof(CRenderAttributes) == 0x390, "CRenderAttributes size");
