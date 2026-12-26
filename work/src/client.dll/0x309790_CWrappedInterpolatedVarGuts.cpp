// src: RTTI (.?AV?$CWrappedInterpolatedVarGuts@VQAngle@@$00V1@$0A@V?$CInterpolatedVar@VQAngle@@@@@@,
//            .?AV?$CWrappedInterpolatedVarGuts@VVector@@$00V1@$0A@V?$CInterpolatedVar@VVector@@@@@@,
//            .?AV?$CWrappedInterpolatedVarGuts@VCNetworkViewOffsetVector@@$00V1@$0A@V?$CInterpolatedVar@VCNetworkViewOffsetVector@@@@@@,
//            .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@UTransformHistory_t@@VCGameSceneNode@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UEnableRenderingInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UEnableRenderingInfo_t@@@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UMeshGroupMaskInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UMeshGroupMaskInfo_t@@@@@@)
// Schema provenance: work/schemas/client.dll.json (CNetworkVarChainer=24B, CNetworkViewOffsetVector=96B)
// Reconstructed Source 2 CWrappedInterpolatedVarGuts::NoteChanged (0x309790/0x7e1530 288 B; 0x616710 294 B),
// CInterpolatedVarProceduralUsingOwnerLerp::GetCurrentValue (0x7208d0, 97 B x4),
// and CInterpolatedVarArrayBase<T>::IsInterpolatedEqual (0x257870, 265 B x2; 0x79d560, 251 B x2).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>

class QAngle {
public:
    float x, y, z;
};
static_assert(sizeof(QAngle) == 12, "QAngle size");

class Vector {
public:
    float x, y, z;
};
static_assert(sizeof(Vector) == 12, "Vector size");

// Schema: CNetworkVarChainer (24 B, work/schemas/client.dll.json)
struct CNetworkVarChainer {
    void* m_pEntity;           // +0x00
    int32_t m_nPathIndex;      // +0x08
    int32_t m_nPathSubIndex;   // +0x0c
    void* m_pChangeAccessor;   // +0x10
};
static_assert(sizeof(CNetworkVarChainer) == 24, "CNetworkVarChainer size");

// Schema: CNetworkedQuantizedFloat (24 B component of CNetworkViewOffsetVector)
struct CNetworkedQuantizedFloat {
    float m_flValue;           // +0x00
    uint16_t m_nBitCount;      // +0x04
    uint16_t m_nEncodeFlags;   // +0x06
    float m_flMinValue;        // +0x08
    float m_flMaxValue;        // +0x0c
    float m_flLowValue;        // +0x10
    float m_flHighValue;       // +0x14
};
static_assert(sizeof(CNetworkedQuantizedFloat) == 24, "CNetworkedQuantizedFloat size");

// Schema: CNetworkViewOffsetVector (96 B, work/schemas/client.dll.json)
struct CNetworkViewOffsetVector {
    CNetworkVarChainer __m_pChainEntity; // +0x00
    CNetworkedQuantizedFloat m_vecX;     // +0x18 (24)
    CNetworkedQuantizedFloat m_vecY;     // +0x30 (48)
    CNetworkedQuantizedFloat m_vecZ;     // +0x48 (72)
};
static_assert(sizeof(CNetworkViewOffsetVector) == 96, "CNetworkViewOffsetVector size");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecX) == 24, "m_vecX offset");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecY) == 48, "m_vecY offset");
static_assert(offsetof(CNetworkViewOffsetVector, m_vecZ) == 72, "m_vecZ offset");

struct InterpContextEntry_t {
    int32_t m_nMode;     // +0x00
    int32_t m_nSubMode;  // +0x04
    int32_t m_nTick;     // +0x08
    float m_flTime;      // +0x0c
    int32_t m_nFlags;    // +0x10
};
static_assert(sizeof(InterpContextEntry_t) == 20, "InterpContextEntry_t size");

struct InterpContextStack_t {
    InterpContextEntry_t* m_pEntries; // +0x00 (0x1190c98)
    int32_t m_nAlloc;                 // +0x08
    int32_t m_nGrow;                  // +0x0c
    int32_t m_nCount;                 // +0x10 (0x1190ca8)

    inline int Count() const { return m_nCount; }
    inline const InterpContextEntry_t& Tail() const {
        int idx = m_nCount - 1;
        return m_pEntries[idx];
    }
};
extern InterpContextStack_t g_InterpContextStack; // src: client.dll:0x1190c98

// One instance per wrapped type: client.dll:0x309dd0 (12-byte vectors), 0x618fb0 (CNetworkViewOffsetVector).
template <typename T>
class CInterpolatedVarCore {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void OnChanged(int slot, bool bChanged); // slot 30 (+0xf0)
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45();
    virtual bool IsAlwaysInterpolated(); // slot 46 (+0x170)

    void* m_pData; // +0x08

    bool NoteChangedCore(int slot, const void* pValue, int nFlags);
};

template <typename T>
class CWrappedInterpolatedVarGuts {
public:
    virtual void v0();
    T* m_pWrappedVar;           // +0x08
    T m_ValueSlots[2];          // +0x10 (2x QAngle=24 B -> +0x28; 2x CNetworkViewOffsetVector=192 B -> +0xd0)
    CInterpolatedVarCore<T> m_Var; // +0x28 or +0xd0

    const void* GetContextValue(int nContext, float flTime); // src: client.dll:0x3098b0

    inline int ResolveContext() {
        if (g_InterpContextStack.Count() != 0) {
            const InterpContextEntry_t& top = g_InterpContextStack.Tail();
            switch (top.m_nMode) {
            case -1:
                return 0;
            case 0:
                if (top.m_nSubMode == 1) {
                    return 0;
                }
                break;
            case 1:
                return (top.m_nSubMode == 1) ? 1 : -1;
            default:
                return -1;
            }
        }
        return m_Var.IsAlwaysInterpolated() ? -1 : 1;
    }

    // client.dll:0x309790 / 0x7e1530 (288 B, +0x28) & 0x616710 (294 B, +0xd0)
    virtual bool NoteChanged(int slot, int nFlags) {
        bool bChanged;
        if (slot == 1 || m_Var.IsAlwaysInterpolated()) {
            bChanged = m_Var.NoteChangedCore(slot, m_Var.m_pData, nFlags);
            if (m_Var.IsAlwaysInterpolated()) {
                slot = 0;
            }
        } else {
            int nContext = ResolveContext();
            const void* pVal = GetContextValue(nContext, -1.0f);
            bChanged = m_Var.NoteChangedCore(slot, pVal, nFlags);
        }
        if (bChanged) {
            m_Var.OnChanged(slot, true);
        }
        return bChanged;
    }
};
static_assert(offsetof(CWrappedInterpolatedVarGuts<QAngle>, m_Var) == 0x28, "QAngle m_Var offset");
static_assert(offsetof(CWrappedInterpolatedVarGuts<CNetworkViewOffsetVector>, m_Var) == 0xd0, "CNetworkViewOffsetVector m_Var offset");

struct DebugSinkHolder {
    void* m_pSink;
    void (*m_pCallback)(void*, void*, int, void*);
};

extern void CopyProceduralData(void* pSrc, void* pDst); // src: client.dll:0x713850

class CInterpolatedVarProceduralBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual DebugSinkHolder* GetPreSink(); // slot 54 (+0x1b0)

    void* m_pValue;              // +0x08
    void* m_pVarHistory;         // +0x10
    void* m_pLastNetworkedValue; // +0x18
    uint8_t m_fType;             // +0x20
    uint8_t m_nMaxCount;         // +0x21

    // client.dll:0x7208d0 (97 B, 4x twins)
    virtual void* GetCurrentValue(void* pOut) {
        int nElements = m_nMaxCount & 0x3f;
        void* pData = m_pValue;
        DebugSinkHolder* pHolder = GetPreSink();
        pHolder->m_pCallback(pHolder->m_pSink, pData, nElements, this);
        CopyProceduralData(m_pValue, pOut);
        return pOut;
    }
};
static_assert(offsetof(CInterpolatedVarProceduralBase, m_nMaxCount) == 0x21, "m_nMaxCount offset");

struct EnableRenderingInfo_t {
    uint16_t m_nGroupBits;
    uint8_t m_bEnabled;

    bool operator==(const EnableRenderingInfo_t& rhs) const {
        return rhs.m_bEnabled == m_bEnabled && rhs.m_nGroupBits == m_nGroupBits;
    }
};
static_assert(sizeof(EnableRenderingInfo_t) == 4, "EnableRenderingInfo_t size");

struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;

    bool operator==(const MeshGroupMaskInfo_t& rhs) const {
        return rhs.m_nMask == m_nMask;
    }
};
static_assert(sizeof(MeshGroupMaskInfo_t) == 8, "MeshGroupMaskInfo_t size");

template <typename T>
class CInterpolatedVarArrayCheck {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual DebugSinkHolder* GetPreSink(); // slot 54 (+0x1b0)

    T* m_pValue;                 // +0x08
    void* m_pVarHistory;         // +0x10
    void* m_pLastNetworkedValue; // +0x18
    uint8_t m_fType;             // +0x20
    uint8_t m_nMaxCount;         // +0x21

    int Interpolate_Internal(int slot, T* pOut, float flTime, int nParam5, int nFlags); // src: client.dll:0x257710

    // client.dll:0x257870 (265 B), 0x79d560 (251 B)
    virtual bool IsInterpolatedEqual(int slot, float flTime, int nParam5) {
        int nElements = m_nMaxCount & 0x3f;
        T* pData = m_pValue;
        DebugSinkHolder* pHolder = GetPreSink();
        pHolder->m_pCallback(pHolder->m_pSink, pData, nElements, this);
        int nCount = m_nMaxCount & 0x3f;
        T* pCur = m_pValue;
        size_t nBytes = ((static_cast<size_t>(nCount) * sizeof(T) + 0x1f) & ~static_cast<size_t>(0xf));
        uintptr_t pRaw = reinterpret_cast<uintptr_t>(_alloca(nBytes));
        T* pTemp = reinterpret_cast<T*>((pRaw + 0x10) & ~static_cast<uintptr_t>(0xf));
        Interpolate_Internal(slot, pTemp, flTime, nParam5, 0);
        for (int i = 0; i < (m_nMaxCount & 0x3f); ++i) {
            if (!(pTemp[i] == pCur[i])) {
                return false;
            }
        }
        return true;
    }
};

CWrappedInterpolatedVarGuts<QAngle>* CreateWrappedGutsQAngle() { return new CWrappedInterpolatedVarGuts<QAngle>(); }
CWrappedInterpolatedVarGuts<Vector>* CreateWrappedGutsVector() { return new CWrappedInterpolatedVarGuts<Vector>(); }
CWrappedInterpolatedVarGuts<CNetworkViewOffsetVector>* CreateWrappedGutsViewOffset() { return new CWrappedInterpolatedVarGuts<CNetworkViewOffsetVector>(); }
CInterpolatedVarProceduralBase* CreateProcBase() { return new CInterpolatedVarProceduralBase(); }
CInterpolatedVarArrayCheck<EnableRenderingInfo_t>* CreateCheckEnable() { return new CInterpolatedVarArrayCheck<EnableRenderingInfo_t>(); }
CInterpolatedVarArrayCheck<MeshGroupMaskInfo_t>* CreateCheckMask() { return new CInterpolatedVarArrayCheck<MeshGroupMaskInfo_t>(); }
