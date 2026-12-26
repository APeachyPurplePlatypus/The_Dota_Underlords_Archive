#pragma once
// src: RTTI (15 shipped CInterpolatedVarArrayBase<T, bAllowStatic, bProcedural, LerpFuncs>
//            specializations across client.dll + server.dll: 52 method rows + 33 dtor rows = 85 rows);
//      imp:tier0.dll!g_pMemAlloc (via read-only source2/tier0_memalloc.h);
//      disasm client.dll:0x255970 (34 B), 0x2559a0 (85 B), 0x258630 (112 B), 0x257e50 (374 B),
//             client.dll:0x2590a0..0x2591c9 (297 B, 3-chunk CHAININFO dtor).
// Unified Source 2 CInterpolatedVarArrayBase header (keeps tier1_containers.h, tier0_memalloc.h,
// client_entities.h, and mathlib_types.h read-only with 0 ODR collisions).

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

// Region-aware extension of IMemAlloc (slot 10 +0x50 = FreeRegion) without redefining IMemAlloc
class IMemAllocRegion : public IMemAlloc {
public:
    // slot 10 (+0x50) is IMemAlloc::RegionFree now that the shared interface declares all its slots (hs3 2026-11-29)
    void FreeRegion(uint8_t nRegion, void* pMem) { RegionFree(nRegion, pMem); }
};

// ODR-identical with work/include/source2/tier1/kv3.h & client_entities.h
class Color {
public:
    uint8_t r, g, b, a;
    Color() {
        r = 0;
        g = 0;
        b = 0;
        a = 0;
    }
    Color(int rr, int gg, int bb, int aa) {
        r = static_cast<uint8_t>(rr);
        g = static_cast<uint8_t>(gg);
        b = static_cast<uint8_t>(bb);
        a = static_cast<uint8_t>(aa);
    }
};
static_assert(sizeof(Color) == 4, "Color size");

// Owning CUtlString helper (avoids ODR clash with read-only tier1_containers.h CUtlString)
struct CInterpUtlString {
    char* m_pString;

    CInterpUtlString() : m_pString(nullptr) {}
    ~CInterpUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }
    void Purge();                          // src: client.dll:0xaf4d00
    void Format(const char* pFormat, ...); // src: client.dll:0xbf6df0
};

struct CFmtStr256 {
    void* m_pVtable;
    bool m_bQuietTruncation;
    char m_szText[256];
    int32_t m_nLength;

    CFmtStr256(const char* pszFormat, ...); // src: client.dll:0x090530
    const char* Access() const { return m_szText; }
};

struct InterpContextEntry {
    const char* m_pszName;
    int32_t m_nContext;
    int32_t m_nPad;
};

extern InterpContextEntry g_InterpContextTable[]; // src: client.dll:0x10a2c80

extern Color GetInterpContextColor(int32_t nContext); // src: client.dll:0x8bbb00

struct InterpLogHeader {
    CInterpUtlString m_strHeader;
    Color m_Color;
};

inline const char* LookupInterpContextName(int32_t nContext) {
    for (const InterpContextEntry* p = g_InterpContextTable; p->m_pszName != nullptr; ++p) {
        if (p->m_nContext == nContext) {
            return p->m_pszName;
        }
    }
    return "__UNKNOWN__";
}

struct InterpSampleState {
    uint64_t m_Field0;
    uint32_t m_Field1;
    uint64_t m_Field2;
    uint32_t m_Field3;
    uint64_t m_Field4;
    uint32_t m_Field5;
    union {
        uint64_t m_Field6;
        struct {
            uint32_t m_nField6Lo;
            float m_flFraction;
        };
    };
    uint16_t m_Field7;

    InterpSampleState()
        : m_Field0(0), m_Field1(0), m_Field2(0), m_Field3(0)
        , m_Field4(0), m_Field5(0), m_Field6(0), m_Field7(0)
    {}
};
static_assert(offsetof(InterpSampleState, m_flFraction) == 0x34, "InterpSampleState::m_flFraction");

struct InterpQueryOut {
    int32_t m_nStatus;
    int32_t m_nReserved;
};

struct CInterpolationLerpFuncs {
    void* m_pContext;
    void (*m_pfnCopy)(void* pContext, void* pValue, int nCount, void* pVar);

    CInterpolationLerpFuncs() {
        // client.dll 0x3096b6 clears both pointers in a single unaligned store.
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
    }
};
static_assert(sizeof(CInterpolationLerpFuncs) == 16, "Interpolation callback size");

// The callback of slot 55 takes one argument more than the one of slot 54: client.dll:0x2577d0 passes 0 for it. guess: names
struct CInterpolationUpdateFuncs {
    void* m_pContext;
    void (*m_pfnUpdated)(void* pContext, void* pValue, int nCount, void* pVar, int nFlags);

    CInterpolationUpdateFuncs() { _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128()); }
};


// One history entry of the ring (8 bytes, client.dll:0x8d182 and 0x8d1d8); newest entry first.
struct InterpHistoryEntry_t {
    int32_t m_nTick;
    uint8_t m_nSlot; // guess: name, the value storage that the entry uses
};

struct CHistoryRingBuffer {
    void* m_pData;
    uint32_t m_nHeadIdx : 6;
    uint32_t m_nStride : 7;
    uint32_t m_nCount : 6;
    uint32_t m_nCapacity : 6;
    uint32_t m_nFlags : 7;
    int32_t m_nLastHead; // bit mask of the free value slots: Clear sets every bit, client.dll:0x8d1dd sets those of dropped entries
    uint64_t m_nMeta0;
    uint64_t m_nMeta1;

    void Clear() {
        m_nHeadIdx = 0;
        m_nCount = 0;
        m_nLastHead = -1;
    }

    // The ring helpers below are expanded in client.dll:0x8d100; guess: names.
    const InterpHistoryEntry_t& Entry(int nIndex) const {
        int nPosition = m_nHeadIdx + nIndex;
        if (nPosition >= static_cast<int>(m_nCapacity))
            nPosition -= m_nCapacity;
        return static_cast<const InterpHistoryEntry_t*>(m_pData)[nPosition];
    }

    void Truncate(int nNewCount) {
        if (nNewCount < static_cast<int>(m_nCount)) {
            for (int i = nNewCount; i < static_cast<int>(m_nCount); ++i)
                m_nLastHead |= 1 << Entry(i).m_nSlot;
            m_nCount = nNewCount;
        }
    }

    ~CHistoryRingBuffer() {
        m_nCapacity = 0;
        if (m_pData) {
            void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(7));
            static_cast<IMemAllocRegion*>(g_pMemAlloc)->FreeRegion(0x37, pAligned[-1]);
        }
        m_pData = nullptr;
        Clear();
    }
};
static_assert(sizeof(CHistoryRingBuffer) == 0x20, "CHistoryRingBuffer size");

template <typename T>
class CGlobalInterpolationLerpFuncs {};

template <typename T, typename Owner>
class COwnerInterpolationLerpFuncs {};

class IInterpolatedVar {
public:
    virtual ~IInterpolatedVar() {} // slot 0 (+0x00)
    virtual void v01(); virtual void v02();
    virtual float GetInterpolationAmount(int nHistory); // slot 3 (+0x18), public SDK name
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual CInterpUtlString GetDebugName(int nDebugIndex); // slot 15 (+0x78)
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    
    virtual void CopyToOutput(void* pOut); // slot 36 (+0x120); guess: name, the value without interpolation
    virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual void FormatDebugHeader(const char* pszOp, int nContext, InterpLogHeader* pOut); // slot 47 (+0x178)
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual CInterpolationLerpFuncs* GetLerpFuncs(); // slot 54 (+0x1b0)
    virtual CInterpolationUpdateFuncs* GetUpdateFuncs(); // slot 55 (+0x1b8): client.dll:0x2577c7
};

#define INTERP_MAX_INT(a, b) (((a) > (b)) ? (a) : (b))

template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;                  // +0x08
    CHistoryRingBuffer* m_pHistory; // +0x10
    int32_t m_nHistoryCount;      // +0x18
    int32_t m_nLastNetworkedTick; // +0x1c
    uint8_t m_nType;              // +0x20
    uint8_t m_nMaxCountBits;      // +0x21
    uint8_t m_nFlags;             // +0x22
    int8_t m_nDebugIndex;         // +0x23

    int InternalInterpolate(int nMode, T* pOut, float flCurrentTime, int nInterpFlags, int nExtra);
    bool IsInterpolatedEqual(int nMode, float flCurrentTime, int nInterpFlags); // slot 33, client.dll:0x30a6d0, 0x7e2ad0. guess: name
    void EvaluateInterpolation(int nMode, T* pOut, float flCurrentTime, InterpSampleState* pState); // client.dll:0x8ce80, 0x285e80, 0x30cb10
    void RemoveEntriesPreviousTo(int nHistory, int nTick); // client.dll:0x8d100, public SDK name
    bool InternalSample(int nMode, InterpSampleState* pState, float flCurrentTime, int nInterpFlags, InterpQueryOut* pOut);
    bool InternalReset(int nMode, T* pValue, int nFlags);

    int GetNumHistories() const {
        return (m_nType & 0x20) ? 2 : 1;
    }

    CHistoryRingBuffer* GetHistory(int nIndex) {
        if (nIndex == 0) {
            return m_pHistory;
        }
        if (m_nType & 0x20) {
            return &m_pHistory[1];
        }
        return nullptr;
    }

    // client.dll:0x2590a0..0x2591c9 (297 B coalesced 3-chunk CHAININFO dtor)
    virtual ~CInterpolatedVarArrayBase() override {
        for (int i = 0; i < GetNumHistories(); ++i) {
            CHistoryRingBuffer* pHist = GetHistory(i);
            if (pHist) {
                pHist->Clear();
            }
        }
        delete[] m_pHistory;
        // Only the procedural instances own m_pValue: client.dll:0x2590a0 (third argument true) frees it,
        // 0x30aa00, 0x619260 and 0x7e2d90 (third argument false) do not.
        if (PROCEDURAL) {
            g_pMemAlloc->Free(m_pValue);
        }
    }

    // client.dll:0x255970 (34 B, slot 6)
    int Interpolate(int nMode, float flCurrentTime, int nInterpFlags, int nExtra) {
        return InternalInterpolate(nMode, m_pValue, flCurrentTime, nInterpFlags, nExtra);
    }

    // client.dll:0x2559a0 (85 B, slot 7)
    bool CheckInterpolateStatus(int nMode, float flCurrentTime, int nInterpFlags) {
        InterpSampleState state;
        InterpQueryOut out;
        InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &out);
        return out.m_nStatus == 0;
    }

    // client.dll:0x2585c0, 0x2a2e90, 0x30a990, 0x618750, 0x77a220, 0x77b300, 0x77c4e0 (103 B x7)
    float GetInterpolationFraction(int nMode, float flCurrentTime, int nInterpFlags) {
        InterpSampleState state;
        InterpQueryOut out;
        if (!InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &out)) {
            return 1.0f;
        }
        return state.m_flFraction;
    }

    // client.dll:0x258630 (112 B, slot 51)
    bool ResetAndCopy(int nMode, int nFlags) {
        int nCount = m_nMaxCountBits & 0x3F;
        T* pValue = m_pValue;
        CInterpolationLerpFuncs* pFuncs = GetLerpFuncs();
        pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, this);
        return InternalReset(nMode, m_pValue, nFlags);
    }

    // client.dll:0x257e50 (374 B, slot 47)
    virtual void FormatDebugHeader(const char* pszOp, int nContext, InterpLogHeader* pOut) override {
        static int s_nMaxOpWidth = 12; // one pair per instance: client.dll:0x1052f40/0x1052f44, 0x106a2c4/0x106a2c0; guess: names
        static int s_nMaxNameWidth = 25;
        CInterpUtlString strName = GetDebugName(m_nDebugIndex >> 2);
        int nName = INTERP_MAX_INT(strName.Length(), s_nMaxNameWidth);
        s_nMaxNameWidth = nName;
        s_nMaxOpWidth = INTERP_MAX_INT(static_cast<int>(strlen(pszOp)), s_nMaxOpWidth);

        CFmtStr256 fmt("%%%d.%ds [%%3.3s] (%%5d) %%%d.%ds:", s_nMaxOpWidth, s_nMaxOpWidth, s_nMaxNameWidth, s_nMaxNameWidth);

        pOut->m_strHeader.Format(fmt.Access(), pszOp, LookupInterpContextName(nContext), m_nLastNetworkedTick, strName.Get());
        pOut->m_Color = GetInterpContextColor(nContext);
    }
};

// src: RTTI CInterpolatedVar<QAngle> in client.dll, vftable 0xd97990.
template <typename T>
class CInterpolatedVar
    : public CInterpolatedVarArrayBase<T, false, false, CGlobalInterpolationLerpFuncs<T>> {
public:
    // Slot 54 overrides IInterpolatedVar::GetLerpFuncs for this value type.
    CInterpolationLerpFuncs* GetLerpFuncs() override {
        static CInterpolationLerpFuncs funcs;
        return &funcs;
    }

    // src: guess - slot 55 has its own empty callback, independent of slot 58.
    virtual CInterpolationUpdateFuncs* GetUpdateFuncs() {
        static CInterpolationUpdateFuncs funcs;
        return &funcs;
    }
    virtual void v56();
    virtual void v57();

    // src: guess - slot 58 returns a per-type, initially empty interpolation callback.
    virtual CInterpolationLerpFuncs* GetDefaultLerpFuncs() {
        static CInterpolationLerpFuncs funcs;
        return &funcs;
    }
};
