// src: RTTI (.?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@_NVNetworkVar_m_PredNetBoolVariables@CAnimGraphNetworkedVariables@@$0?0@@$05@@,
//            .?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@HVNetworkVar_m_PredNetIntVariables@CAnimGraphNetworkedVariables@@$0?0@@$04@@)
// Reconstructed Source 2 CUtlVectorPredictionCopyDataOps<VecT, FieldType>::TransferData
// (client.dll:0x2d8600..0x2d8bc6, 1,478 B coalesced 3-chunk CHAININFO, 13-14 twins in client.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4
};
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    LeafCodeInfo_t(const char* f, int l, const char* fn); // src: client.dll:0x090830
};

struct MiniDumpUserStream_t {
    const void* m_pData;
    size_t m_nSize;
    MiniDumpUserStream_t(const void* pData, size_t nSize); // src: client.dll:0x090870
};

struct MiniDumpOptions_t {
    const char* m_pszPrefix;
    uint32_t m_nFlags;
    MiniDumpUserStream_t m_Stream;
    void* m_pReserved;
    MiniDumpOptions_t(const char* pszPrefix, uint32_t nFlags, const MiniDumpUserStream_t& stream); // src: client.dll:0x090840
};

__declspec(dllimport) extern int LOG_GENERAL;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
__declspec(dllimport) void Msg(const char* pMsg, ...);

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
        uint16_t* m_pElements;
        uint16_t m_InlineElements[8];
    };
    int16_t m_nCount;
    bool m_bReadOnly;

    CFieldPath(const CFieldPath& other) {
        m_bReadOnly = false;
        Path_SetCount(other.m_nCount);
        if (m_nCount > 0) {
            const uint16_t* pSrc = other.m_bReadOnly ? other.m_pElements : other.m_InlineElements;
            memcpy(m_InlineElements, pSrc, static_cast<size_t>(m_nCount) * sizeof(uint16_t));
        }
    }

    void Path_SetCount(int nCount) {
        if (nCount > 6) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                LoggingSystem_Log(
                    LOG_GENERAL,
                    LS_HIGHEST_SEVERITY,
                    LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h", 0x1d3, "CFieldPath::Path_SetCount"),
                    "Path_SetCount failed, depth already == DEFAULT_MAX_PATH_DEPTH(%d)",
                    6);
            }
            if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
                InvokeMiniDumpHandler(nullptr, opts, true);
            }
            Plat_ExitProcess(1);
        }
        m_nCount = static_cast<int16_t>(nCount);
    }

    void Path_AddToTail(int nElem) {
        if (m_bReadOnly) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                LoggingSystem_Log(
                    LOG_GENERAL,
                    LS_HIGHEST_SEVERITY,
                    LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h", 0x1c5, "CFieldPath::Path_AddToTail"),
                    "Path_AddToTail failed for read only CFieldPath");
            }
            if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
                InvokeMiniDumpHandler(nullptr, opts, true);
            }
            Plat_ExitProcess(1);
        }
        if (m_nCount >= 6) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                LoggingSystem_Log(
                    LOG_GENERAL,
                    LS_HIGHEST_SEVERITY,
                    LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h", 0x1c2, "CFieldPath::Path_AddToTail"),
                    "Path_AddToTail failed, depth already == DEFAULT_MAX_PATH_DEPTH(%d)",
                    6);
            }
            if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
                InvokeMiniDumpHandler(nullptr, opts, true);
            }
            Plat_ExitProcess(1);
        }
        m_InlineElements[m_nCount++] = static_cast<uint16_t>(nElem);
    }

    void Path_PopLast() {
        if (m_bReadOnly) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                LoggingSystem_Log(
                    LOG_GENERAL,
                    LS_HIGHEST_SEVERITY,
                    LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h", 0x1f6, "CFieldPath::Path_PopLast"),
                    "Path_PopLast failed for read only CFieldPath");
            }
            if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
                InvokeMiniDumpHandler(nullptr, opts, true);
            }
            Plat_ExitProcess(1);
        }
        --m_nCount;
    }

    CUtlString ToString() const; // src: client.dll:0xc22c10
};
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

struct datamap_t {
    void* dataDesc;
    int32_t dataNumFields;
    const char* dataClassName;
    datamap_t* baseMap;
    int32_t m_nPackedSize;
    void* m_pOptimizedDataMap;
    void* m_pExtra;
};

struct CDataMapOptimizer {
    datamap_t* m_pRootMap;
    bool m_bForceRebuild;

    void Optimize(datamap_t* pMap); // src: client.dll:0x31ad30
};

class IPredictionCopyBuffer {
public:
    virtual void v0();
    virtual int32_t GetStorageType();      // slot 1 (+0x08)
    virtual void v2();
    virtual void* GetBasePtr();            // slot 3 (+0x18)
    virtual void v4();
    virtual int32_t GetWriteOffset();      // slot 5 (+0x28)
};

struct PredictionSide_t {
    IPredictionCopyBuffer* m_pBuffer;
    void* m_pSideData;
};

struct PredictionFieldDesc_t {
    void* m_pField0;
    void* m_pField1;
    void* m_pField2;
};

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

    void TransferData(const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc); // src: client.dll:0x3211a0
};
static_assert(offsetof(CPredictionCopy, m_bSpew) == 0x91, "m_bSpew offset");

struct PredictionCopyContext_t {
    PredictionSide_t m_Dst;
    PredictionSide_t m_Src;
    PredictionFieldDesc_t m_FieldDesc;
    CPredictionCopy* m_pCopy;
};

template <typename T>
struct CUtlVectorBase {
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    int32_t Count() const { return m_Size; }
    void InsertMultipleBefore(int32_t nElem, int32_t nNum);

    void SetCount(int32_t nCount) {
        int32_t nDelta = nCount - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = nCount;
        }
    }
};

struct PackedArrayHeader_t {
    int32_t m_nCount;
    int32_t m_nOffset;
};

template <typename VecT>
struct CPredictionCopyUtlVector {
    void* m_pVtable;
    datamap_t* m_pMap;
    int32_t m_nStorageType;
    VecT* m_pVector;
    IPredictionCopyBuffer* m_pBuffer;
    void* m_pReserved;
    PackedArrayHeader_t* m_pPackedHeader;
    CFieldPath m_Path;
    bool m_bSpew;

    CPredictionCopyUtlVector(const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew); // src: client.dll:0x2ea1b0

    void* GetElement(int32_t nIndex);                                             // src: client.dll:0x2e8fd0
    void CopyElementsFrom(const void* pSrc, int32_t nCount, int32_t nStartIndex); // src: client.dll:0x2e9530

    int32_t GetCount() const {
        if (m_nStorageType == 1) {
            if (m_bSpew) {
                Msg("%s reading array count %d\n", m_Path.ToString().Get(), m_pPackedHeader->m_nCount);
            }
            return m_pPackedHeader->m_nCount;
        }
        return m_pVector->Count();
    }

    void SetCount(int32_t nCount) {
        if (m_nStorageType == 1) {
            int32_t nOff = m_pBuffer->GetWriteOffset();
            if (m_bSpew) {
                Msg("%s writing array count %d\n", m_Path.ToString().Get(), nCount);
            }
            m_pPackedHeader->m_nCount = nCount;
            m_pPackedHeader->m_nOffset = nOff;
        } else {
            m_pVector->SetCount(nCount);
        }
    }

    void ClearForCopy() {
        if (m_nStorageType == 1) {
            if (m_pMap && !m_pMap->m_pOptimizedDataMap) {
                CDataMapOptimizer opt;
                opt.m_pRootMap = m_pMap;
                opt.m_bForceRebuild = false;
                opt.Optimize(m_pMap);
            }
            if (m_bSpew) {
                Msg("%s copying array count %d\n", m_Path.ToString().Get(), 0);
            }
            m_pPackedHeader->m_nCount = 0;
            m_pPackedHeader->m_nOffset = 0;
        } else {
            m_pVector->SetCount(0);
        }
    }
};
static_assert(sizeof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>) == 0x58, "CPredictionCopyUtlVector size");
static_assert(offsetof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>, m_nStorageType) == 0x10, "m_nStorageType offset");
static_assert(offsetof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>, m_pBuffer) == 0x20, "m_pBuffer offset");
static_assert(offsetof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>, m_pPackedHeader) == 0x30, "m_pPackedHeader offset");
static_assert(offsetof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>, m_Path) == 0x38, "m_Path offset");
static_assert(offsetof(CPredictionCopyUtlVector<CUtlVectorBase<bool>>, m_bSpew) == 0x50, "m_bSpew offset");

class IPredictionCopyDataOps {
public:
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0;
};

template <typename VecT>
class CUtlVectorPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    // client.dll:0x2d8600..0x2d8bc6 (1,478 B coalesced CHAININFO)
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CPredictionCopyUtlVector<VecT> src(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CPredictionCopyUtlVector<VecT> dst(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);
        int32_t nCount = src.GetCount();
        if (pMap) {
            dst.SetCount(nCount);
            CFieldPath elemPath(*pPath);
            for (int32_t i = 0; i < nCount; ++i) {
                elemPath.Path_AddToTail(i);
                void* pSrcElem = src.GetElement(i);
                void* pDstElem = dst.GetElement(i);
                pCtx->m_pCopy->TransferData(&elemPath, pMap, pDstElem, pSrcElem);
                elemPath.Path_PopLast();
            }
        } else if (nCount > 0) {
            dst.CopyElementsFrom(src.GetElement(0), nCount, 0);
        } else {
            dst.ClearForCopy();
        }
    }
};

template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<bool>>;
