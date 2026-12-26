// src: RTTI (.?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@_NVNetworkVar_m_PredNetBoolVariables@CAnimGraphNetworkedVariables@@$0?0@@$05@@,
//            .?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@HVNetworkVar_m_PredNetIntVariables@CAnimGraphNetworkedVariables@@$0?0@@$04@@,
//            .?AV?$CUtlVectorPredictionCopyDataOps@V?$CUtlVector@_NV?$CUtlMemory@_NH@@@@$05@@,
//            .?AV?$CUtlVectorPredictionCopyDataOps@V?$CUtlVector@HV?$CUtlMemory@HH@@@@$04@@)
// Reconstructed Source 2 CUtlVectorPredictionCopyDataOps<VecT, FieldType>::CompareData() (LTCG /GL):
//   - client.dll:0x2d8bd0 (1,288 B, 1-byte elem twins: 0x2d8bd0, 0x2d9f30, 0x2dfcb0, 0x2e0e60)
//   - client.dll:0x2db080 (1,295 B, 4-byte elem twins: 0x2db080, 0x2dc3b0, 0x2e1f90, 0x2e30c0, 0x7e5ce0)
//   - Also Vector (12-byte elem) & Quaternion (16-byte elem) instantiations.
// Compiler: MSVC 14.29.30037 (`--profile valve /GL /Ob3` linked via `link_ltcg.sh`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4,
};

struct LeafCodeInfo_t {
    const char* m_pszFile;
    int m_nLine;
    const char* m_pszFunc;

    LeafCodeInfo_t(const char* pszFile, int nLine, const char* pszFunc); // src: client.dll:0x090830
};

struct MiniDumpUserStream_t {
    void* m_pData;
    size_t m_nSize;
    uint32_t m_nType;

    MiniDumpUserStream_t(void* pData, size_t nSize, uint32_t nType); // src: client.dll:0x090870
};

struct MiniDumpOptions_t {
    const char* m_pszPrefix;
    uint32_t m_nTypeFlags;
    MiniDumpUserStream_t m_UserStream;

    MiniDumpOptions_t(const char* pszPrefix, uint32_t nTypeFlags, const MiniDumpUserStream_t& stream); // src: client.dll:0x090840
};
static_assert(sizeof(MiniDumpOptions_t) == 0x28, "MiniDumpOptions_t size");

__declspec(dllimport) extern int LOG_GENERAL;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, LoggingSeverity_t severity);
__declspec(dllimport) int LoggingSystem_Log(int nChannelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pszFormat, ...);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionPointers, const MiniDumpOptions_t* pOptions, bool bForce);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
__declspec(dllimport) void Msg(const char* pMsg, ...);

static const char* k_pszFieldPathFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h";

#define FIELDPATH_FATAL(nLine, pszFunc, pszFmt, ...) \
    do { \
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) { \
            LeafCodeInfo_t code(k_pszFieldPathFile, nLine, pszFunc); \
            LoggingSystem_Log(LOG_GENERAL, LS_HIGHEST_SEVERITY, code, pszFmt, ##__VA_ARGS__); \
        } \
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) { \
            MiniDumpUserStream_t stream(nullptr, 0, 0); \
            MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), stream); \
            InvokeMiniDumpHandler(nullptr, &opts, true); \
        } \
        Plat_ExitProcess(1); \
    } while (0)

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge(); // src: client.dll:0xaf4d00
};

struct CFieldPath {
    union {
        uint16_t* m_pDynamicPath;
        uint16_t m_InlinePath[8];
    };
    int16_t m_nCount;
    bool m_bReadOnly;

    CUtlString ToString() const; // src: client.dll:0xc22c10

    void Path_SetCount(int nCount) {
        if (nCount > 6) {
            FIELDPATH_FATAL(0x1d3, "CFieldPath::Path_SetCount", "Path_SetCount failed, depth already == DEFAULT_MAX_PATH_DEPTH(%d)", 6);
        }
        m_nCount = static_cast<int16_t>(nCount);
    }

    void CopyFrom(const CFieldPath& other) {
        m_bReadOnly = false;
        int nCount = other.m_nCount;
        Path_SetCount(nCount);
        if (m_nCount > 0) {
            const uint16_t* pSrc = other.m_bReadOnly ? other.m_pDynamicPath : other.m_InlinePath;
            memcpy(m_InlinePath, pSrc, static_cast<size_t>(nCount) * sizeof(uint16_t));
        }
    }

    void Path_AddToTail(int nIndex) {
        if (m_bReadOnly) {
            FIELDPATH_FATAL(0x1c5, "CFieldPath::Path_AddToTail", "Path_AddToTail failed for read only CFieldPath");
        }
        if (m_nCount >= 6) {
            FIELDPATH_FATAL(0x1c2, "CFieldPath::Path_AddToTail", "Path_AddToTail failed, depth already == DEFAULT_MAX_PATH_DEPTH(%d)", 6);
        }
        m_InlinePath[m_nCount++] = static_cast<uint16_t>(nIndex);
    }

    void Path_PopLast() {
        if (m_bReadOnly) {
            FIELDPATH_FATAL(0x1f6, "CFieldPath::Path_PopLast", "Path_PopLast failed for read only CFieldPath");
        }
        --m_nCount;
    }
};
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

struct datamap_t;
struct typedescription_t;

struct PredictionSide_t {
    void* m_pBuffer;
    void* m_pSideData;
};

struct PredictionFieldDesc_t {
    void* m_pField0;
    void* m_pField1;
    void* m_pField2;
};

extern int PredictionCopy_CompareField(void* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc, int idx);
extern void PredictionCopy_LogStep(void* pCopy, const char* pszTag, int nCode);

class CPredictionCopy {
public:
    void* m_pVtable;
    void* m_pDstBuffer;
    void* m_pSrcBuffer;
    void* m_pField3;
    void* m_pField4;
    void* m_pField5;
    void* m_pField6;
    void* m_pField7;
    void* m_pField8;
    void* m_pField9;
    void* m_pField10;
    void* m_pField11;
    void* m_pField12;
    void* m_pField13;
    void* m_pField14;
    void* m_pField15;
    void* m_pField16;
    void* m_pField17;
    bool m_bPerformCopy;
    bool m_bSpew;

    void CompareData(const CFieldPath* pPath, int nUnusedFlags, datamap_t* pMap, void* pDst, void* pSrc);
};
static_assert(offsetof(CPredictionCopy, m_bSpew) == 0x91, "m_bSpew offset");

void CPredictionCopy::CompareData(const CFieldPath* pPath, int nUnusedFlags, datamap_t* pMap, void* pDst, void* pSrc) {
    (void)nUnusedFlags;
    if (m_bSpew) {
        PredictionCopy_LogStep(this, "compare_begin", 1);
    }
    int nDiffs = 0;
    for (int i = 0; i < 64; ++i) {
        int r = PredictionCopy_CompareField(this, pPath, pMap, pDst, pSrc, i);
        switch (r) {
        case 0: break;
        case 1: PredictionCopy_LogStep(this, "cmp_float", i); nDiffs += 1; break;
        case 2: PredictionCopy_LogStep(this, "cmp_int", i); nDiffs += 2; break;
        case 3: PredictionCopy_LogStep(this, "cmp_vec", i); nDiffs += 3; break;
        case 4: PredictionCopy_LogStep(this, "cmp_str", i); nDiffs += 4; break;
        case 5: PredictionCopy_LogStep(this, "cmp_ehandle", i); nDiffs += 5; break;
        case 6: PredictionCopy_LogStep(this, "cmp_bool", i); nDiffs += 6; break;
        case 7: PredictionCopy_LogStep(this, "cmp_short", i); nDiffs += 7; break;
        case 8: PredictionCopy_LogStep(this, "cmp_char", i); nDiffs += 8; break;
        case 9: PredictionCopy_LogStep(this, "cmp_color", i); nDiffs += 9; break;
        case 10: PredictionCopy_LogStep(this, "cmp_quat", i); nDiffs += 10; break;
        case 11: PredictionCopy_LogStep(this, "cmp_embed", i); nDiffs += 11; break;
        case 12: PredictionCopy_LogStep(this, "cmp_custom", i); nDiffs += 12; break;
        default:
            PredictionCopy_LogStep(this, "compare_abort", r);
            return;
        }
        if (m_bPerformCopy && nDiffs > 100) {
            PredictionCopy_LogStep(this, "compare_limit", nDiffs);
            break;
        }
    }
    if (nDiffs > 0 && m_bSpew) {
        PredictionCopy_LogStep(this, "compare_done", nDiffs);
    }
}

struct PredictionCopyContext_t {
    PredictionSide_t m_Dst;
    PredictionSide_t m_Src;
    PredictionFieldDesc_t m_FieldDesc;
    CPredictionCopy* m_pCopy;
};

template <typename T>
struct CUtlVectorSim {
    int32_t m_Size;
    T* m_pMemory;
};

template <typename T>
struct CPredictionCopyUtlVector {
    void* m_pField0;
    void* m_pField1;
    int32_t m_nStorageType;      // +0x10
    CUtlVectorSim<T>* m_pVector; // +0x18
    void* m_pField4;
    void* m_pField5;
    int32_t* m_pPackedCount;     // +0x30
    CFieldPath m_Path;           // +0x38
    bool m_bSpew;                // +0x50

    CPredictionCopyUtlVector(const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew); // src: client.dll:0x2ea1b0
    T* GetElement(int nIndex); // src: client.dll:0x2e8fd0

    int GetCount() const {
        if (m_nStorageType == 1) {
            if (m_bSpew) {
                Msg("%s count %d\n", m_Path.ToString().Get(), *m_pPackedCount);
            }
            return *m_pPackedCount;
        }
        return m_pVector->m_Size;
    }
};
static_assert(sizeof(CPredictionCopyUtlVector<bool>) == 0x58, "CPredictionCopyUtlVector size");
static_assert(offsetof(CPredictionCopyUtlVector<bool>, m_nStorageType) == 0x10, "m_nStorageType offset");
static_assert(offsetof(CPredictionCopyUtlVector<bool>, m_pVector) == 0x18, "m_pVector offset");
static_assert(offsetof(CPredictionCopyUtlVector<bool>, m_pPackedCount) == 0x30, "m_pPackedCount offset");
static_assert(offsetof(CPredictionCopyUtlVector<bool>, m_Path) == 0x38, "m_Path offset");
static_assert(offsetof(CPredictionCopyUtlVector<bool>, m_bSpew) == 0x50, "m_bSpew offset");

class IPredictionCopyDataOps {
public:
    virtual int CompareData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0;
};

template <typename T, int FieldType>
class CUtlVectorPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    virtual int CompareData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CPredictionCopyUtlVector<T> src(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CPredictionCopyUtlVector<T> dst(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);

        int nSrcCount = src.GetCount();
        int nDstCount = dst.GetCount();
        if (nSrcCount != nDstCount) {
            return 0;
        }
        if (nDstCount <= 0) {
            return 1;
        }
        if (!pMap) {
            T* pDst0 = dst.GetElement(0);
            T* pSrc0 = src.GetElement(0);
            return memcmp(pSrc0, pDst0, static_cast<size_t>(nDstCount) * sizeof(T)) == 0 ? 1 : 0;
        }

        CFieldPath subPath;
        subPath.CopyFrom(*pPath);
        for (int i = 0; i < nDstCount; ++i) {
            subPath.Path_AddToTail(i);
            T* pSrcElem = src.GetElement(i);
            T* pDstElem = dst.GetElement(i);
            pCtx->m_pCopy->CompareData(&subPath, 0, pMap, pDstElem, pSrcElem);
            subPath.Path_PopLast();
        }
        return 1;
    }
};

struct Vector3f { float x, y, z; };
struct Quaternion4f { float x, y, z, w; };

template class CUtlVectorPredictionCopyDataOps<bool, 5>;
template class CUtlVectorPredictionCopyDataOps<int32_t, 4>;
template class CUtlVectorPredictionCopyDataOps<Vector3f, 3>;
template class CUtlVectorPredictionCopyDataOps<Quaternion4f, 15>;

extern "C" {
__declspec(dllexport) void CallVecCompareA(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 1, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallVecCompareB(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 2, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallVecCompareC(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 3, pMap, pDst, pSrc);
}
}
