// src: RTTI (CInterpolatedVarArrayBase<T> / CInterpolatedVarProcedural<T> / CInterpolatedVar<T> open methods in client.dll & server.dll)
// Schema provenance: work/schemas/client.dll.json (CNetworkVarChainer=24B, CNetworkViewOffsetVector=96B)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T>::Setup (0x255760, 123 B), DebugLogLatest<T> (0x255830 193 B & 0x2a2240 200 B 3-chunk CHAININFO),
// NotifyAndCommit (0x257a00, 80 B), FormatEmpty (0x255d60, 40 B), FormatEnableRenderingInfo (0x255df0, 122 B),
// and FormatVector (0x30a500 & 0x7e2900, 83 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);  // slot 1 (+0x08)
    virtual void v2();
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void v4();
    virtual void Free(void* pMem);      // slot 5 (+0x28)
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

void* operator new[](size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

void operator delete[](void* pMem) noexcept {
    if (pMem) {
        g_pMemAlloc->Free(pMem);
    }
}

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    CUtlString(const char* pStr) : m_pString(nullptr) { Set(pStr); }
    void Set(const char* pStr);               // src: client.dll:0xbf7c40
    void Format(const char* pFormat, ...);    // src: client.dll:0xbf6df0
};

class Vector {
public:
    float x, y, z;
};
static_assert(sizeof(Vector) == 12, "Vector size");

struct EnableRenderingInfo_t {
    uint16_t m_nGroupBits;
    uint8_t m_bEnabled;
};
static_assert(sizeof(EnableRenderingInfo_t) == 4, "EnableRenderingInfo_t size");

struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;
};
static_assert(sizeof(MeshGroupMaskInfo_t) == 8, "MeshGroupMaskInfo_t size");

struct AnimationOperationHistory_t {
    uint32_t m_nSequence;
    float m_flCycle;
    float m_flWeight;
    float m_flPrevCycle;
    float m_flPlaybackRate;
    uint32_t m_nFlags;
    uint32_t m_nLayer;
};
static_assert(sizeof(AnimationOperationHistory_t) == 0x1c, "AnimationOperationHistory_t size");

struct CIKInterpolationState {
    float m_vPos[3];
    float m_flWeight;
    float m_qRot[4];
    float m_flBlendTime;
    uint32_t m_nFlags;
    void* m_pTarget;
    float m_vPole[3];
    float m_flScale;
    void* m_pChain;
    void* m_pAux;
    uint64_t m_nBoneMask;
};
static_assert(sizeof(CIKInterpolationState) == 0x58, "CIKInterpolationState size");

struct CClothSnapshotState {
    void* m_pSnapshot;
    void* m_pOwner;
    float m_vBoundsMin[3];
    float m_vBoundsMax[3];
    float m_flTime;
    uint32_t m_nCount;
    void* m_pNodeData;
    void* m_pAuxData;
    float m_vWind[3];
    float m_flGravity;
    float m_vOrigin[3];
    float m_flScale;
    float m_qRotation[4];
    void* m_pConstraints;
};
static_assert(sizeof(CClothSnapshotState) == 0x78, "CClothSnapshotState size");

struct CCompositeParentSpaceState {
    float m_Mat[10];
    void* m_pParent;
    void* m_pBone;
    uint16_t m_nAttachment;
    uint8_t m_nFlags;
};
static_assert(sizeof(CCompositeParentSpaceState) == 0x40, "CCompositeParentSpaceState size");

// Schema: CNetworkVarChainer (24 B) & CNetworkViewOffsetVector (96 B), work/schemas/client.dll.json
struct CNetworkVarChainer {
    void* m_pEntity;
    int32_t m_nPathIndex;
    int32_t m_nPathSubIndex;
    void* m_pChangeAccessor;
};
static_assert(sizeof(CNetworkVarChainer) == 24, "CNetworkVarChainer size");

struct CNetworkedQuantizedFloat {
    float m_flValue;
    uint16_t m_nBitCount;
    uint16_t m_nEncodeFlags;
    float m_flMinValue;
    float m_flMaxValue;
    float m_flLowValue;
    float m_flHighValue;
};
static_assert(sizeof(CNetworkedQuantizedFloat) == 24, "CNetworkedQuantizedFloat size");

struct CNetworkViewOffsetVector {
    CNetworkVarChainer __m_pChainEntity;
    CNetworkedQuantizedFloat m_vecX;
    CNetworkedQuantizedFloat m_vecY;
    CNetworkedQuantizedFloat m_vecZ;
};
static_assert(sizeof(CNetworkViewOffsetVector) == 96, "CNetworkViewOffsetVector size");

struct DebugSinkHolder {
    void* m_pSink;
    void (*m_pCallback)(void*, void*, int, void*);
};

struct PostSinkHolder {
    void* m_pSink;
    void (*m_pCallback)(void*, void*, int, void*, int);
};

struct InterpHistoryEntryMeta_t {
    float m_flChangeTime; // +0x00
    int16_t m_nValueIdx;  // +0x04
    int16_t m_nFlags;     // +0x06
};
static_assert(sizeof(InterpHistoryEntryMeta_t) == 8, "InterpHistoryEntryMeta_t size");

struct InterpHistoryBlock_t {
    uint8_t* m_pBuffer;          // +0x00
    uint32_t m_nHead : 6;        // +0x08 bits 0..5
    uint32_t m_nElemCount : 6;   // +0x08 bits 6..11
    uint32_t m_nUnusedBit : 1;   // +0x08 bit 12
    uint32_t m_nCount : 6;       // +0x08 bits 13..18
    uint32_t m_nCapacity : 6;    // +0x08 bits 19..24
    uint32_t m_nRestBits : 7;    // +0x08 bits 25..31
    int32_t m_nField0c;          // +0x0c
    void* m_pField10;            // +0x10
    void* m_pField18;            // +0x18
};
static_assert(sizeof(InterpHistoryBlock_t) == 0x20, "InterpHistoryBlock_t size");

class IInterpolatedVarBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void CommitData(); // slot 35 (+0x118)
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual DebugSinkHolder* GetPreSink();  // slot 54 (+0x1b0)
    virtual PostSinkHolder* GetDebugSink(); // slot 55 (+0x1b8)
};

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVarBase {
public:
    T* m_pValue;                         // +0x08
    InterpHistoryBlock_t* m_pVarHistory; // +0x10
    void* m_pLastNetworkedValue;         // +0x18
    uint8_t m_fType;                     // +0x20
    uint8_t m_nMaxCount;                 // +0x21 (low 6 bits = element count)

    // client.dll:0x255760 & 0x79b930 (123 B)
    virtual void Setup(T*, uint8_t nType) {
        m_fType = (m_fType & 0xf8) | (nType & 7);
        delete[] m_pValue;
        m_pValue = new T[m_nMaxCount & 0x3f];
        memset(m_pValue, 0, static_cast<size_t>(m_nMaxCount & 0x3f) * sizeof(T));
    }

    // client.dll:0x255830 (193 B 3-chunk) & 0x2a2240 (200 B 3-chunk) & all CInterpolatedVar* strides
    virtual void DebugLogLatest(int slot) {
        InterpHistoryBlock_t* pHist = (slot == 0)
            ? m_pVarHistory
            : ((m_fType & 0x20) ? (m_pVarHistory + 1) : nullptr);
        if (!pHist) {
            return;
        }
        if (pHist->m_nCount == 0) {
            return;
        }
        uint8_t* pBuf = pHist->m_pBuffer;
        uint32_t nHead = pHist->m_nHead;
        uint32_t nCap = pHist->m_nCapacity;
        int nIdx = (nHead < nCap) ? static_cast<int>(nHead) : static_cast<int>(nHead - nCap);
        uint32_t nValSlot = static_cast<uint32_t>(static_cast<int>(reinterpret_cast<const InterpHistoryEntryMeta_t*>(pBuf)[nIdx].m_nValueIdx));
        uint32_t nStride = pHist->m_nElemCount;
        T* pEntry = reinterpret_cast<T*>(pBuf + static_cast<size_t>(pHist->m_nCapacity) * sizeof(InterpHistoryEntryMeta_t)) + (nValSlot * nStride);
        int nElements = m_nMaxCount & 0x3f;
        PostSinkHolder* pHolder = GetDebugSink();
        pHolder->m_pCallback(pHolder->m_pSink, pEntry, nElements, this, 1);
    }

    // client.dll:0x257a00 (80 B)
    virtual void NotifyAndCommit(void* pArg) {
        int nElements = m_nMaxCount & 0x3f;
        DebugSinkHolder* pHolder = GetPreSink();
        pHolder->m_pCallback(pHolder->m_pSink, pArg, nElements, this);
        CommitData();
    }

    // client.dll:0x255d60 & 0x77b940 (40 B)
    virtual CUtlString FormatEmpty() {
        return CUtlString("");
    }
};

static inline CUtlString FormatEnableInfo(const EnableRenderingInfo_t& info) {
    CUtlString str;
    str.Format("Enable : %d SplitScreen %X", info.m_bEnabled, info.m_nGroupBits);
    return str;
}

static inline CUtlString FormatViewOffsetVec3(const Vector& v) {
    CUtlString str;
    str.Format("%8.3f %8.3f %8.3f", v.x, v.y, v.z);
    return str;
}

static inline CUtlString FormatVec3(const Vector& v) {
    CUtlString str;
    str.Format("%10.5f %10.5f %10.5f", v.x, v.y, v.z);
    return str;
}

class CInterpolatedVarEnableRendering : public CInterpolatedVarArrayBase<EnableRenderingInfo_t> {
public:
    // client.dll:0x255df0 & server.dll:0x0b0340 (122 B)
    virtual CUtlString FormatValue() {
        int nElements = m_nMaxCount & 0x3f;
        EnableRenderingInfo_t* pData = m_pValue;
        DebugSinkHolder* pHolder = GetPreSink();
        pHolder->m_pCallback(pHolder->m_pSink, pData, nElements, this);
        return FormatEnableInfo(*m_pValue);
    }
};

class CInterpolatedVarViewOffset : public CInterpolatedVarArrayBase<Vector> {
public:
    // client.dll:0x30a500 (83 B, "%8.3f %8.3f %8.3f")
    virtual CUtlString FormatValue() {
        return FormatViewOffsetVec3(*m_pValue);
    }
};

class CInterpolatedVarVector : public CInterpolatedVarArrayBase<Vector> {
public:
    // client.dll:0x7e2900 (83 B, "%10.5f %10.5f %10.5f")
    virtual CUtlString FormatValue() {
        return FormatVec3(*m_pValue);
    }
};

template class CInterpolatedVarArrayBase<float>;
template class CInterpolatedVarArrayBase<MeshGroupMaskInfo_t>;
template class CInterpolatedVarArrayBase<AnimationOperationHistory_t>;
template class CInterpolatedVarArrayBase<CIKInterpolationState>;
template class CInterpolatedVarArrayBase<CClothSnapshotState>;
template class CInterpolatedVarArrayBase<CCompositeParentSpaceState>;
template class CInterpolatedVarArrayBase<CNetworkViewOffsetVector>;
CInterpolatedVarEnableRendering* CreateInterpEnable() { return new CInterpolatedVarEnableRendering(); }
CInterpolatedVarViewOffset* CreateInterpViewOffset() { return new CInterpolatedVarViewOffset(); }
CInterpolatedVarVector* CreateInterpVector() { return new CInterpolatedVarVector(); }
