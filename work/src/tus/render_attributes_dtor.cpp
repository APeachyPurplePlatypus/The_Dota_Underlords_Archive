// src: server.dll:0x4235b0, client.dll:0x08fea0 (CRenderAttributes::~CRenderAttributes, 643 B)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include`).

#include <string.h>
#include <xmmintrin.h>
#include "source2/render_attributes.h"

template <typename T, int N>
struct alignas(16) RenderAttrOverflowNode_t {
    RenderAttrOverflowNode_t* m_pNext;
    uint32_t m_aKeys[N];
    T m_aValues[N];
};

struct RenderMatrixPairAttr_t {
    float m_flValues[8];
};

static_assert(sizeof(RenderAttrOverflowNode_t<void*, 4>) == 0x40, "pointer overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<RenderResourceAttr_t, 4>) == 0x80, "resource overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<RenderTextureAttr_t, 4>) == 0x60, "buffer overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<RenderTextureAttr_t, 8>) == 0xb0, "texture overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<int32_t, 12>) == 0x70, "scalar overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<RenderMatrixPairAttr_t, 4>) == 0xa0, "matrix overflow node size");
static_assert(sizeof(RenderAttrOverflowNode_t<Vector4D, 4>) == 0x60, "vec4 overflow node size");

template <int Lanes>
static inline void ZeroKeyVecs(__m128i* pKeyVecs) {
    __m128 z = _mm_setzero_ps();
    for (int i = 0; i < Lanes; ++i) {
        *reinterpret_cast<__unaligned __m128*>(pKeyVecs + i) = z;
    }
}

template <typename NodeT, typename BucketT, int Lanes>
static inline void ClearAttrBucket(BucketT& bucket) {
    while (bucket.m_pOverflowHead != nullptr) {
        NodeT* pCur = static_cast<NodeT*>(bucket.m_pOverflowHead);
        NodeT* pNext = pCur->m_pNext;
        delete pCur;
        bucket.m_pOverflowHead = pNext;
    }
    ZeroKeyVecs<Lanes>(bucket.m_aKeyVecs);
    bucket.m_pOverflowTail = nullptr;
}

template <typename T, int N>
inline CRenderAttrBucket<T, N>::~CRenderAttrBucket() {
    ClearAttrBucket<RenderAttrOverflowNode_t<T, N>, CRenderAttrBucket<T, N>, (N + 3) / 4>(*this);
}

template <>
inline CRenderAttrBucket<Vector4D, 8>::~CRenderAttrBucket() {
    ClearAttrBucket<RenderAttrOverflowNode_t<Vector4D, 4>, CRenderAttrBucket<Vector4D, 8>, 2>(*this);
}

template <>
inline CRenderAttrBucket<RenderTextureAttr_t, 8>::~CRenderAttrBucket() {
    while (m_pOverflowHead != nullptr) {
        auto* pCur = static_cast<RenderAttrOverflowNode_t<RenderTextureAttr_t, 8>*>(m_pOverflowHead);
        auto* pNext = pCur->m_pNext;
        delete pCur;
        m_pOverflowHead = pNext;
    }
    const uint32_t* pKeys = reinterpret_cast<const uint32_t*>(m_aKeyVecs);
    for (int i = 0; i < 8; ++i) {
        if (pKeys[i] != 0) {
            m_aValues[i].m_pHandle = nullptr;
        }
    }
    ZeroKeyVecs<2>(m_aKeyVecs);
    m_pOverflowTail = nullptr;
}

inline CRenderMatrixAttrBucket::~CRenderMatrixAttrBucket() {
    ClearAttrBucket<RenderAttrOverflowNode_t<RenderMatrixPairAttr_t, 4>, CRenderMatrixAttrBucket, 1>(*this);
}

// src: server.dll:0x4235b0, client.dll:0x08fea0 (CRenderAttributes::~CRenderAttributes, 643 B)
CRenderAttributes::~CRenderAttributes() {
}
