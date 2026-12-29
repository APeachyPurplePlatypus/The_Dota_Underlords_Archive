#pragma once
// src: RTTI (.?AV?$CInterpolatedVarProceduralUsingOwnerLerp@VCHistoryId@@VCAnimGraphHistoryInterpolationHook@@@@,
//      .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@UTransformHistory_t@@VCGameSceneNode@@@@;
//      str "[h] %8llx (%-30.30s) <%3.3s> [loc] %-33.33s [abs] %-33.33s [ang] %-33.33s [s] %5.3f" @ 0xe4d5d0)
// Canonical Source 2 CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT> header (client.dll).

#include <emmintrin.h>
#include <xmmintrin.h>
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "tier0_memalloc.h"

struct CInterpFixedStringBuf {
    uint8_t m_OpaqueHead[0x10c]; // +0x00..+0x10c // RULE-EXCEPTION: filler-member, opaque CBufferString stack buffer before m_nLength (+0x10c)
    int32_t m_nLength;           // +0x10c

    void Format(const char* pszFmt, ...); // src: client.dll:0x90530
};
static_assert(offsetof(CInterpFixedStringBuf, m_nLength) == 0x10c, "CInterpFixedStringBuf::m_nLength");

extern int32_t g_nTransformHistoryDebugWidth; // src: client.dll:0x107ffe8

class CHistoryId {
public:
    double m_flTime; // +0x00

    CHistoryId() : m_flTime(0.0) {}

    // Of its own, so that the growing ring (client.dll:0x2ea5f0, 0x2f1060) keeps the test for plain copies.
    CHistoryId& operator=(const CHistoryId& other) {
        m_flTime = other.m_flTime;
        return *this;
    }

    bool operator==(const CHistoryId& other) const { return m_flTime == other.m_flTime; } // client.dll:0x2d5b50
};
static_assert(sizeof(CHistoryId) == 0x08, "CHistoryId size");

struct CTransformSimdPair_t {
    __m128 m_vPosition;
    __m128 m_orientation;

    CTransformSimdPair_t& operator=(const CTransformSimdPair_t& rhs) {
        m_vPosition = rhs.m_vPosition;
        m_orientation = rhs.m_orientation;
        return *this;
    }
};
static_assert(sizeof(CTransformSimdPair_t) == 0x20, "CTransformSimdPair_t size");

struct TransformHistory_t {
    CTransformSimdPair_t m_LocalTransform; // +0x00
    CTransformSimdPair_t m_AbsTransform;   // +0x20
    float m_flLocalScale;                  // +0x40
    float m_flAbsScale;                    // +0x44
    void* m_pParent;                       // +0x48
    int32_t m_nFlags;                      // +0x50
    bool m_bLocalInvalid;                  // +0x54
    bool m_bAbsInvalid;                    // +0x55

    TransformHistory_t() : m_nFlags(0) {}
    bool operator==(const TransformHistory_t& rhs) const; // src: client.dll:0x713470
};
static_assert(offsetof(TransformHistory_t, m_nFlags) == 0x50, "TransformHistory_t::m_nFlags");
static_assert(sizeof(TransformHistory_t) == 0x60, "TransformHistory_t size");

class CAnimGraphHistoryInterpolationHook;
class CGameSceneNode;

template <typename T>
struct InterpOwnerHook_t {
    void* m_pObject;
    void (*m_pfnCopyOut)(void* pObject, T* pOut, int32_t nCount, void* pVar);

    InterpOwnerHook_t() {
        // client.dll 0x2cfad6 clears both pointers in one unaligned store.
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
    }

    void operator()(T* pOut, int32_t nCount, void* pVar) const {
        m_pfnCopyOut(m_pObject, pOut, nCount, pVar);
    }
};

template <typename T, typename OwnerT>
class CInterpolatedVarProceduralUsingOwnerLerp {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual InterpOwnerHook_t<T>* GetOwnerHook(); // slot 54 (+0x1b0)
    virtual void v055(); virtual void v056(); virtual void v057();
    // src: guess - slot 58 returns the per-specialization default callback.
    virtual InterpOwnerHook_t<T>* GetDefaultLerpFuncs() {
        static InterpOwnerHook_t<T> hook;
        return &hook;
    }

    T* m_pValue;               // +0x08
    uint64_t m_nReserved10;    // +0x10
    uint64_t m_nReserved18;    // +0x18
    uint8_t m_fType : 3;       // +0x20
    uint8_t m_nTypePad : 5;
    uint8_t m_nMaxCount : 6;   // +0x21
    uint8_t m_nCountPad : 2;

    void InterpolateSample(int32_t nTick, T* pTemp, float flTime, int32_t nFlags, int32_t nExtra);

    void Setup(void* pVar, int32_t nType);
    int32_t GetTransformDebugWidth();
    bool CompareHistoryIdInterpolated(int32_t nTick, float flTime, int32_t nFlags);
    bool IsInterpolatedEqual(int32_t nTick, float flTime, int32_t nFlags); // slot 33, client.dll:0x720ab0
};
