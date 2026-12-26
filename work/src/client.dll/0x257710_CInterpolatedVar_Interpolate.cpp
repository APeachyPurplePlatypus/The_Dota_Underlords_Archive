// src: RTTI (CInterpolatedVarArrayBase<T>::Interpolate_Internal, 11x identical-shape 347 B 3-chunk CHAININFO in client.dll & server.dll)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T>::Interpolate_Internal (client.dll:0x257710..0x25786b, 168+144+35=347 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>

extern float g_flTickInterval; // src: client.dll:0x10a2cc8

struct InterpInfo_t {
    void* m_pOlder;       // +0x00
    int32_t m_nOlderIdx;  // +0x08
    void* m_pNewer;       // +0x10
    int32_t m_nNewerIdx;  // +0x18
    void* m_pPrev;        // +0x20
    int32_t m_nPrevIdx;   // +0x28
    void* m_pNext;        // +0x30
    uint16_t m_nFlags;    // +0x38

    InterpInfo_t()
        : m_pOlder(nullptr),
          m_nOlderIdx(0),
          m_pNewer(nullptr),
          m_nNewerIdx(0),
          m_pPrev(nullptr),
          m_nPrevIdx(0),
          m_pNext(nullptr),
          m_nFlags(0) {}
};
static_assert(sizeof(InterpInfo_t) == 0x40, "InterpInfo_t size");
static_assert(offsetof(InterpInfo_t, m_nFlags) == 0x38, "m_nFlags offset");

class IInterpDebugSink {
public:
    virtual void v0();
    virtual void LogValue(void* pOut, int nCount, void* pVar, int nExtra); // +0x08
};

struct DebugSinkHolder {
    IInterpDebugSink* m_pSink;
    void (*m_pCallback)(IInterpDebugSink*, void*, int, void*, int);
};

class CInterpolatedVarArrayBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetInterpolationAmount(int slot); // slot 3 (+0x18)
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void CopyToOutput(void* pOut); // slot 36 (+0x120)
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54();
    virtual DebugSinkHolder* GetDebugSink(); // slot 55 (+0x1b8)

    void* m_pValue;              // +0x08
    void* m_pVarHistory;         // +0x10
    void* m_pLastNetworkedValue; // +0x18
    uint8_t m_fType;             // +0x20
    uint8_t m_nMaxCount;         // +0x21 (low 6 bits hold element count)

    bool FindInterpolationInfo(int slot, InterpInfo_t* pInfo, float flTime, int nParam5, int* pOutResult); // src: client.dll:0x258060
    void EvaluateInterpolation(int slot, void* pOut, float flTime, InterpInfo_t* pInfo); // src: client.dll:0x2573a0
    void RemoveEntriesOlderThan(int slot, int nTick); // src: client.dll:0x08d100

    int Interpolate_Internal(int slot, void* pOut, float flCurrentTime, int nParam5, int nFlags);
};
static_assert(offsetof(CInterpolatedVarArrayBase, m_nMaxCount) == 0x21, "m_nMaxCount offset");

int CInterpolatedVarArrayBase::Interpolate_Internal(int slot, void* pOut, float flCurrentTime, int nParam5, int nFlags) {
    int nResult;
    InterpInfo_t info;
    if (!FindInterpolationInfo(slot, &info, flCurrentTime, nParam5, &nResult)) {
        CopyToOutput(pOut);
    } else {
        EvaluateInterpolation(slot, pOut, flCurrentTime, &info);
    }
    if (nFlags & 1) {
        int nElements = m_nMaxCount & 0x3f;
        DebugSinkHolder* pHolder = GetDebugSink();
        pHolder->m_pCallback(pHolder->m_pSink, pOut, nElements, this, 0);
        float flCurTime = static_cast<float>(static_cast<int>(flCurrentTime / g_flTickInterval + 0.5f)) * g_flTickInterval;
        int nInterpTicks = static_cast<int>((GetInterpolationAmount(slot) + 0.05f) / g_flTickInterval + 0.5f);
        RemoveEntriesOlderThan(slot, static_cast<int>(flCurTime) - nInterpTicks - 1);
    }
    return nResult;
}
