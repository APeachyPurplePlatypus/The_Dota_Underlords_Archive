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

#include "source2/interpolated_var_history.h"

#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED // the entity headers bring their own Color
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
#endif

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

// One entry of the history as the sample functions take it: its tick and where its values lie. src: InterpSampleState below holds three
// of them, and client.dll:0x258060 fills it. guess: names
struct InterpSampleEntry_t {
    const void* m_pValues; // of the type of the variable
    int32_t m_nTick;

    InterpSampleEntry_t() : m_pValues(nullptr), m_nTick(0) {}

    template <typename T>
    const T* Values() const {
        return static_cast<const T*>(m_pValues);
    }
};

// Where a time lies in the history. src: CInterpolationInfo of the public SDK; client.dll:0x258060 fills it. guess: names
// m_Entries[3] array default-construction matches client.dll:0x618380 (aligns post-ctor InternalInterpolate entry to 16 B).
struct InterpSampleState {
    union {
        InterpSampleEntry_t m_Entries[3];
        struct {
            InterpSampleEntry_t m_Newer;
            InterpSampleEntry_t m_Older;
            InterpSampleEntry_t m_Oldest;
        };
    };
    float m_flLerpFraction;  // +0x30
    float m_flFraction;      // +0x34
    bool m_bHermite;         // +0x38
    bool m_bNewestEntryOnly; // +0x39

    InterpSampleState() : m_Entries{}, m_flLerpFraction(0.0f), m_flFraction(0.0f), m_bHermite(false), m_bNewestEntryOnly(false) {}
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



template <typename T>
class CGlobalInterpolationLerpFuncs {};

template <typename T, typename Owner>
class COwnerInterpolationLerpFuncs {};

class IInterpolatedVar {
public:
    virtual ~IInterpolatedVar() {} // slot 0 (+0x00)
    virtual void v01(); virtual void v02();
    virtual float GetInterpolationAmount(int nHistory); // slot 3 (+0x18), public SDK name
    virtual void RestoreToLastNetworked(int nMode); // slot 4 (+0x20), public SDK name; client.dll:0x616970
    virtual void Reset(); // slot 5 (+0x28), as in client_wrapped_interpolated_var.h; called at the end of SetMaxCount
    virtual void v06(); virtual void v07();
    virtual void v08();
    virtual bool v09(int nUnknown); // slot 9 (+0x48) client.dll:0x258945
    virtual void v10(); virtual void v11();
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
    virtual void v44();
    virtual int GetSimulationTickIndex(); // slot 45 (+0x168) guess: name; client.dll:0x2588d8 finds the last tick of the simulation with it
    virtual void v46();
    virtual void FormatDebugHeader(const char* pszOp, int nContext, InterpLogHeader* pOut); // slot 47 (+0x178)
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual CInterpolationLerpFuncs* GetLerpFuncs(); // slot 54 (+0x1b0)
    virtual CInterpolationUpdateFuncs* GetUpdateFuncs(); // slot 55 (+0x1b8): client.dll:0x2577c7
};


template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;                  // +0x08
    CHistoryRingBuffer<T>* m_pHistory; // +0x10
    uint32_t m_nLoopingMask;      // +0x18 a bit for each element (client.dll:0x2575e5)
    int32_t m_nLastNetworkedTick; // +0x1c
    union {
        uint8_t m_nType; // +0x20
        struct {
            uint8_t m_nTypeBits : 5;
            uint8_t m_bTwoHistories : 1;
            uint8_t m_bPlainCopy : 1;
            uint8_t m_bTypeFlag7 : 1;
        };
    };
    union {
        uint8_t m_nMaxCountBits; // +0x21
        struct {
            uint8_t m_nMaxCount : 6; // public SDK name
            uint8_t m_nCountFlags : 2;
        };
    };
    union {
        uint8_t m_nFlags; // +0x22
        struct { // guess: names; the constructors write the three parts apart
            uint8_t m_nLowFlags : 3;
            uint8_t m_nValueKind : 3; // 0 when static values are allowed, 7 when not
            uint8_t m_nHighFlags : 2;
        };
    };
    union {
        int8_t m_nDebugIndex; // +0x23
        struct {
            int8_t m_nDebugFlags : 2;
            int8_t m_nDebugNameIndex : 6; // the argument of GetDebugName
        };
    };

    CInterpolatedVarArrayBase(); // expanded in the constructors of the final classes, client.dll:0x60bad0, 0x894770, 0x302390

    // Sets the number of values and starts the history again. public SDK name; client.dll:0x60d300, 0x894a40, 0x302880, 0x30ab20
    void SetMaxCount(int nNewMax);

    int InternalInterpolate(int nMode, T* pOut, float flCurrentTime, int nInterpFlags, int nExtra);
    bool IsInterpolatedEqual(int nMode, float flCurrentTime, int nInterpFlags); // slot 33, client.dll:0x30a6d0, 0x7e2ad0. guess: name
    void EvaluateInterpolation(int nMode, T* pOut, float flCurrentTime, InterpSampleState* pState); // client.dll:0x8ce80, 0x285e80, 0x30cb10
    void RemoveEntriesPreviousTo(int nHistory, int nTick); // client.dll:0x8d100, public SDK name
    // The three functions of the public SDK _Interpolate_Hermite, _Interpolate and _Extrapolate. interpolated_var_evaluate.h
    void InterpolateHermite(T* pOut, float flFraction, InterpSampleEntry_t* pPrevious, const InterpSampleEntry_t* pStart, const InterpSampleEntry_t* pEnd);
    void InterpolateEntries(T* pOut, float flFraction, const InterpSampleEntry_t* pStart, const InterpSampleEntry_t* pEnd); // client.dll:0x616520
    void ExtrapolateEntries(T* pOut, const InterpSampleEntry_t* pOld, const InterpSampleEntry_t* pNew, float flDestinationTime, float flMaxExtrapolationTime);
    bool InternalSample(int nMode, InterpSampleState* pState, float flCurrentTime, int nInterpFlags, InterpQueryOut* pOut);
    bool InternalReset(int nMode, T* pValue, int nTick);
    int GetMaxCount() const { return m_nMaxCountBits & 0x3F; } // public SDK name
    // Copies an entry; an entry of the newest tick is given the last tick of the simulation. client.dll:0x7210b0 guess: name
    void GetHistoryValue(int nMode, int nIndex, T* pOut, int* pTick);
    // client.dll:0x258b70, public SDK names. Nothing reads bFlushNewer: an older entry always goes, and the shipped link drops the
    // argument. The frame of the callers still has its place (client.dll:0x258dc0).
    void AddToHead(int nMode, int nTick, const T* pValue, bool bFlushNewer);
    // Entries at the last tick of the simulation, when the one before the new entry is too old; where the new one is now.
    int FillGap(int nMode, int nTick, int nIndex); // client.dll:0x258870 guess: name
    void RestoreToLastNetworked(int nMode) override; // slot 4, client.dll:0x616970, public SDK name

    // One history or a second one that is kept apart from it; the entries stay in the first. guess: names
    void SetHistoryMode(bool bSingleHistory, bool bTypeFlag7); // slot 44, client.dll:0x779c20, 0x257b30

    virtual void v56();
    virtual void v57();
    virtual CInterpolationLerpFuncs* GetDefaultLerpFuncs(); // slot 58
    virtual LERP_FUNCS* GetInterpolationFuncs();            // slot 59 (+0x1d8) guess: name

    int GetNumHistories() const {
        return (m_nType & 0x20) ? 2 : 1;
    }

    CHistoryRingBuffer<T>* GetHistory(int nIndex) {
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
            CHistoryRingBuffer<T>* pHist = GetHistory(i);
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
    bool ResetAndCopy(int nMode, int nTick) {
        int nCount = m_nMaxCountBits & 0x3F;
        T* pValue = m_pValue;
        CInterpolationLerpFuncs* pFuncs = GetLerpFuncs();
        pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, this);
        return InternalReset(nMode, m_pValue, nTick);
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

template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
void CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::SetHistoryMode(bool bSingleHistory, bool bTypeFlag7) {
    bool bTwoHistories = !bSingleHistory;
    m_bTypeFlag7 = bTypeFlag7;
    if (m_bTwoHistories == bTwoHistories)
        return;

    CHistoryRingBuffer<T>* pOldHistory = m_pHistory;
    m_bTwoHistories = bTwoHistories;
    if (!bTwoHistories) {
        m_pHistory = new CHistoryRingBuffer<T>[1];
    } else {
        m_pHistory = new CHistoryRingBuffer<T>[2];
        m_pHistory[1].SetStride(m_nMaxCountBits & 0x3F);
        m_pHistory[1].m_bPlainCopy = m_bPlainCopy;
    }

    pOldHistory->MoveTo(*m_pHistory);
    m_pHistory->m_nLastChangedTick = pOldHistory->m_nLastChangedTick;
    m_pHistory->m_nGapTicks = pOldHistory->m_nGapTicks;
    m_pHistory->m_flInterpolationAmount = pOldHistory->m_flInterpolationAmount;
    delete[] pOldHistory;
}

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

template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
void CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::SetMaxCount(int nNewMax) {
    nNewMax = INTERP_MAX_INT(1, nNewMax);
    if (nNewMax == m_nMaxCount)
        return;

    m_nMaxCount = nNewMax;
    m_nLoopingMask = 0;
    if (PROCEDURAL) {
        if (m_pValue)
            g_pMemAlloc->Free(m_pValue);
        m_pValue = new T[m_nMaxCount];
        memset(m_pValue, 0, m_nMaxCount * sizeof(T));
    }
    for (int i = 0; i < GetNumHistories(); ++i)
        GetHistory(i)->SetStride(m_nMaxCount);
    Reset();
}
