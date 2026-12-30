#pragma once
// src: RTTI (.?AV?$CWrappedVar@V?$CWrappedInterpolatedVar@VCNetworkViewOffsetVector@@@@@@,
//            .?AV?$CWrappedVar@V?$CWrappedInterpolatedVar@VVector@@@@@@ in client.dll)
//      schema (work/schemas/client.dll.json: CNetworkViewOffsetVector 96 B,
//              m_vecX +24, m_vecY +48, m_vecZ +72; CNetworkVarChainer 24 B)
//      disasm client.dll:0x7e3090, 0x7e30f0, 0x7e31a0, 0x7e3280, 0x7e3410, 0x7e3440, 0x7e34a0,
//             0x7e3560, 0x7e35c0, 0x7e3670, 0x7e37f0, 0x7e3830
// Canonical Source 2 CWrappedVar<CWrappedInterpolatedVar<T>> declarations
// (reads client_entities.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "networked_quantized_float.h"

// CNetworkedQuantizedFloat (24 B, alignment 8): networked_quantized_float.h

// Schema: CNetworkViewOffsetVector (96 B, work/schemas/client.dll.json)
// so6 2026-11-29: constructor client.dll:0x8c690 / copy assignment 0x8c820 are out of line (called by the schema
// class ops client.dll:0x314460, server.dll:0x44cc00).
struct CNetworkViewOffsetVector {
    CNetworkViewOffsetVector();                                               // src: client.dll:0x8c690, server.dll:0x44ccc0
    CNetworkViewOffsetVector& operator=(const CNetworkViewOffsetVector& src); // src: client.dll:0x8c820, server.dll:0xa2050
    union {
        Vector m_vecValue;               // +0x00 (src: client.dll:0x8c690, 0x6184c0)
        CNetworkVarChainer __m_pChainEntity; // +0x00
    };
    CNetworkedQuantizedFloat m_vecX;     // +0x18 (24)
    CNetworkedQuantizedFloat m_vecY;     // +0x30 (48)
    CNetworkedQuantizedFloat m_vecZ;     // +0x48 (72)

    Vector GetValue() const { return m_vecValue; }
};
bool VectorsAreEqual(const Vector& a, const Vector& b, float flTolerance); // src: client.dll:0x30d310
static_assert(sizeof(CNetworkViewOffsetVector) == 96, "CNetworkViewOffsetVector size");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecX) == 24, "CNetworkViewOffsetVector::m_vecX offset");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecY) == 48, "CNetworkViewOffsetVector::m_vecY offset");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecZ) == 72, "CNetworkViewOffsetVector::m_vecZ offset");

// Global interpolation context stack (client.dll:0x1190c98..0x1190ca8)
struct InterpContextEntry_t {
    int32_t m_nMode;     // +0x00
    int32_t m_nSubMode;  // +0x04
    float m_flTime[2];   // +0x08, client.dll:0x283d36
    int32_t m_nFlags;    // +0x10
};
static_assert(sizeof(InterpContextEntry_t) == 20, "InterpContextEntry_t size");

struct InterpContextStack_t {
    InterpContextEntry_t* m_pEntries; // +0x00 (0x1190c98)
    int32_t m_nAlloc;                 // +0x08
    int32_t m_nGrow;                  // +0x0c
    int32_t m_nCount;                 // +0x10 (0x1190ca8)

    inline int32_t Count() const { return m_nCount; }
    inline const InterpContextEntry_t& Tail() const {
        return m_pEntries[m_nCount - 1];
    }
};
extern InterpContextStack_t g_InterpContextStack; // src: client.dll:0x1190c98

// Non-trivial 4-byte history/symbol handle (sret-returned under MSVC x64 ABI)
struct CInterpHistoryHandle {
    int32_t m_nIndex;

    CInterpHistoryHandle() : m_nIndex(-1) {}
    explicit CInterpHistoryHandle(int32_t nIndex) : m_nIndex(nIndex) {}
};
static_assert(sizeof(CInterpHistoryHandle) == 4, "CInterpHistoryHandle size");

// Embedded IInterpolatedVar core inside CWrappedInterpolatedVarStorage<T> (+0xd0 NVO / +0x28 Vector)
class CWrappedInterpolatedVarCore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void Reset();                                                     // slot 5  (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void SetInActiveList(int32_t nSlot, bool bActive);               // slot 12 (+0x60)
    virtual bool HasHistory(int32_t nSlot);                                   // slot 13 (+0x68)
    virtual bool CopyFrom(CWrappedInterpolatedVarCore* pOther);               // slot 14 (+0x70)
    virtual CInterpHistoryHandle GetDebugSymbol();                            // slot 15 (+0x78)
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual CInterpHistoryHandle GetHistoryHandle();                          // slot 27 (+0xd8)
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual bool Interpolate(int32_t nSlot, float flCurrentTime);             // slot 34 (+0x110)
    virtual void v35();
    virtual void GetLatchValue(void* pOutValue);                              // slot 36 (+0x120)
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43();
    virtual void SetInterpolationAmount(bool bFlag, int32_t nMode);           // slot 44 (+0x160)
    virtual int GetTimeIndex(); // slot 45 (+0x168), client.dll:0x7e1293
    virtual bool IsAlwaysInterpolated();                                      // slot 46 (+0x170)

    void* m_pValue;            // +0x08
    void* m_pVarHistory;       // +0x10
    int32_t m_nMaxCount;       // +0x18
    int32_t m_nType;           // +0x1c
    uint8_t m_nInterpFlags;    // +0x20 (bit 0x20 = simulation latch flag)
    uint8_t m_nMaxCountBits;   // +0x21 (low six bits count values), client.dll:0x6193a1

    int GetLatchValueCount() const {
        constexpr uint8_t countMask = 0x3f;
        return m_nMaxCountBits & countMask;
    }

    bool UsesBulkLatchCopy() const {
        constexpr uint8_t bulkCopyFlag = 0x40;
        return (m_nInterpFlags & bulkCopyFlag) != 0;
    }

    template <typename T>
    void CopyLatchValues(T* pOut); // src: guess - typed slot 36 implementation, client.dll:0x619390

    template <typename T>
    void SetLatchValues(const T* pValues); // src: guess - typed slot 37 implementation, client.dll:0x618540

    void SaveHistory(int32_t nSlot); // src: client.dll:0x30d5d0

    inline int32_t GetCurrentInterpSlot() {
        int32_t nSlot = (g_InterpContextStack.Count() == 0)
            ? 0
            : g_InterpContextStack.Tail().m_nMode;
        if (IsAlwaysInterpolated() && nSlot == 1) {
            nSlot = 0;
        }
        return nSlot;
    }
};
static_assert(offsetof(CWrappedInterpolatedVarCore, m_nInterpFlags) == 0x20, "CWrappedInterpolatedVarCore::m_nInterpFlags");

template <typename T>
class CWrappedInterpolatedVarStorage {
public:
    virtual void v00();

    T m_LatchValues[2];                  // +0x08 (2*96 = 192 B for NVO; 2*12 = 24 B for Vector)
    float m_flLatchTimes[2];             // +0xc8 (NVO) / +0x20 (Vector)
    CWrappedInterpolatedVarCore m_Var;   // +0xd0 (NVO) / +0x28 (Vector)

    // src: guess - pair copied into each history registration at 0x283ee6..0x283ef7
    void* m_pHistoryContext;
    void* m_pHistoryCallback;
    bool m_bEnabled; // client.dll:0x7e3860

    const T& GetContextValue(int nSlot, float flTime); // src: client.dll:0x283cd0 (Vector)

    void ApplyLatchSlot(int32_t nSlot);  // src: client.dll:0x08b9f0 (NVO), 0x283e80 (Vector)

    inline void ResetAll() {
        m_Var.Reset();
        for (int32_t i = 0; i < 2; ++i) {
            m_flLatchTimes[i] = -1.0f;
            m_Var.GetLatchValue(&m_LatchValues[i]);
        }
        ApplyLatchSlot(m_Var.IsAlwaysInterpolated() ? 0 : 1);
    }
};
static_assert(offsetof(CWrappedInterpolatedVarStorage<CNetworkViewOffsetVector>, m_flLatchTimes) == 0xc8, "NVO m_flLatchTimes");
static_assert(offsetof(CWrappedInterpolatedVarStorage<CNetworkViewOffsetVector>, m_Var) == 0xd0, "NVO m_Var");
static_assert(offsetof(CWrappedInterpolatedVarStorage<Vector>, m_flLatchTimes) == 0x20, "Vector m_flLatchTimes");
static_assert(offsetof(CWrappedInterpolatedVarStorage<Vector>, m_Var) == 0x28, "Vector m_Var");

template <typename T>
class CWrappedInterpolatedVar {
public:
    T m_Value;                                      // +0x00
    CWrappedInterpolatedVarStorage<T>* m_pStorage;  // +0x60 (NVO) / +0x10 (Vector)

    const T& Get() const;

    inline void RestoreToCurrentContext() {
        if (m_pStorage) {
            int32_t nSlot = m_pStorage->m_Var.GetCurrentInterpSlot();
            m_pStorage->ApplyLatchSlot(nSlot);
        }
    }
};
static_assert(offsetof(CWrappedInterpolatedVar<CNetworkViewOffsetVector>, m_pStorage) == 0x60, "NVO m_pStorage");
static_assert(offsetof(CWrappedInterpolatedVar<Vector>, m_pStorage) == 0x10, "Vector m_pStorage");

template <typename TWrapped>
class CWrappedVar {
public:
    virtual void v00();
    virtual void v01();
    virtual CInterpHistoryHandle GetDebugSymbol();                            // slot 2  (0x7e34a0 / 0x7e3830)
    virtual CWrappedInterpolatedVarCore* GetCore();                           // slot 3  (+0x18)
    virtual bool CopyFrom(CWrappedVar<TWrapped>* pOther);                     // slot 4  (0x7e3440)
    virtual bool NeedsInterpolation(float flCurrentTime);                     // slot 5  (0x7e3410 / 0x7e37f0)
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void SetInterpolationAmount(bool bFlag, int32_t nMode);           // slot 10 (0x7e3280)
    virtual void v11();
    virtual void v12();
    virtual void RestoreToCurrentContext();                                   // slot 13 (0x7e31a0 / 0x7e3670)
    virtual void Reset();                                                     // slot 14 (0x7e30f0 / 0x7e35c0)
    virtual void v15();
    virtual CInterpHistoryHandle GetHistoryHandle();                          // slot 16 (0x7e3090 / 0x7e3560)

    TWrapped* m_pVar; // +0x08
};
static_assert(offsetof(CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>, m_pVar) == 0x08, "CWrappedVar::m_pVar");
