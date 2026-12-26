// src: RTTI (.?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimating@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimatingOverlay@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VCBodyComponentBaseModelEntity@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VCBodyComponentPoint@@@@)
// Reconstructed Source 2 CComponentPredictionCopyDataOps<T> virtual methods (LTCG /GL):
//   - client.dll:0x610370 (586 B, 4 twins)   TransferData()
//   - client.dll:0x6105c0 (551 B, 4 twins)   CompareData()
//   - client.dll:0x6107f0 (838 B, 4 twins)   DescribeData()
//   - client.dll:0x610c70 (134 B, 4 twins)   FindField()
// Compiler: MSVC 14.29.30037 (`--profile valve /GL /Ob3` linked via `link_ltcg.sh`)

#include <stddef.h>
#include <stdint.h>

__declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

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
    bool m_bDynamic;

    CUtlString ToString() const; // src: client.dll:0xc22c10
};
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

struct datamap_t;
struct typedescription_t;

struct CEntityClass {
    const char* m_pszClassName;
    const char* m_pszDesignerName;
    void* m_pParentClass;
    void* m_pSchemaBinding;
    void* m_pDataDescMap;
    void* m_pPredDescMap;
    void* m_pFactory;
    void* m_pScriptDesc;
    void* m_pBindingInfo;
    void* m_pHelperList;
    void* m_pReserved;
    const uint16_t* m_pComponentOffsets;
};
static_assert(offsetof(CEntityClass, m_pComponentOffsets) == 0x58, "m_pComponentOffsets offset");

struct CEntityInstance;

struct CEntityIdentity {
    CEntityInstance* m_pInstance;
    CEntityClass* m_pClass;
};

struct CEntityInstance {
    void* m_pVtable;
    void* m_pScriptInstance;
    CEntityIdentity* m_pEntity;
};
static_assert(offsetof(CEntityInstance, m_pEntity) == 0x10, "m_pEntity offset");

struct CBodyComponentBaseAnimating {
    static int32_t s_nComponentSlot; // src: client.dll:0x10ae740
};

template <typename T>
inline T* FindEntityComponent(CEntityInstance* pEntity) {
    CEntityIdentity* pIdentity = pEntity->m_pEntity;
    CEntityInstance* pInst = pIdentity->m_pInstance;
    if (pInst) {
        uint16_t nOffset = pIdentity->m_pClass->m_pComponentOffsets[T::s_nComponentSlot];
        if (nOffset != 0xFFFFu) {
            return *reinterpret_cast<T**>(reinterpret_cast<uint8_t*>(pInst) + nOffset);
        }
    }
    return nullptr;
}

struct FieldFindResult_t {
    const typedescription_t* m_pFieldDesc;
    void* m_pFieldPtr;
};

extern FieldFindResult_t FindFieldInDataMap(const char* pszFieldName, datamap_t* pMap, void* pObject); // src: client.dll:0x319a90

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

// External helpers called by non-inlined CPredictionCopy methods (LTCG deadArgument drops unused nFlags arg)
extern int PredictionCopy_CompareField(void* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc, int idx);
extern void PredictionCopy_DescribeField(void* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc, int idx);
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

    void TransferData(const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc); // src: client.dll:0x3211a0

    // src: client.dll:0x321950 (LTCG deadArgument strips unused nFlags in r8)
    void CompareData(const CFieldPath* pPath, int nUnusedFlags, datamap_t* pMap, void* pDst, void* pSrc);

    // src: client.dll:0x322430 (LTCG deadArgument strips unused nFlags in r8)
    void DescribeData(const CFieldPath* pPath, int nUnusedFlags, datamap_t* pMap, void* pDst, void* pSrc);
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

void CPredictionCopy::DescribeData(const CFieldPath* pPath, int nUnusedFlags, datamap_t* pMap, void* pDst, void* pSrc) {
    (void)nUnusedFlags;
    if (m_bSpew) {
        PredictionCopy_LogStep(this, "describe_begin", 1);
    }
    for (int i = 0; i < 64; ++i) {
        int r = PredictionCopy_CompareField(this, pPath, pMap, pDst, pSrc, i);
        PredictionCopy_DescribeField(this, pPath, pMap, pDst, pSrc, i);
        switch (r) {
        case 0: break;
        case 1: PredictionCopy_LogStep(this, "desc_float", i); break;
        case 2: PredictionCopy_LogStep(this, "desc_int", i); break;
        case 3: PredictionCopy_LogStep(this, "desc_vec", i); break;
        case 4: PredictionCopy_LogStep(this, "desc_str", i); break;
        case 5: PredictionCopy_LogStep(this, "desc_ehandle", i); break;
        case 6: PredictionCopy_LogStep(this, "desc_bool", i); break;
        case 7: PredictionCopy_LogStep(this, "desc_short", i); break;
        case 8: PredictionCopy_LogStep(this, "desc_char", i); break;
        case 9: PredictionCopy_LogStep(this, "desc_color", i); break;
        case 10: PredictionCopy_LogStep(this, "desc_quat", i); break;
        case 11: PredictionCopy_LogStep(this, "desc_embed", i); break;
        case 12: PredictionCopy_LogStep(this, "desc_custom", i); break;
        default:
            PredictionCopy_LogStep(this, "describe_abort", r);
            return;
        }
        if (m_bPerformCopy) {
            PredictionCopy_LogStep(this, "describe_step", i);
        }
    }
    if (m_bSpew) {
        PredictionCopy_LogStep(this, "describe_end", 0);
    }
}

struct PredictionCopyContext_t {
    PredictionSide_t m_Dst;
    PredictionSide_t m_Src;
    PredictionFieldDesc_t m_FieldDesc;
    CPredictionCopy* m_pCopy;
};

struct CComponentAccessor {
    int32_t m_nStorageType;
    IPredictionCopyBuffer* m_pBuffer;
    void* m_pFieldPtr;
    int32_t* m_pPackedOffset;
    CFieldPath m_Path;
    bool m_bSpew;

    CComponentAccessor(const CFieldPath* pPath, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew); // src: client.dll:0x613600

    void WriteStartOffset() {
        if (m_nStorageType == 1) {
            int32_t nOffset = m_pBuffer->GetWriteOffset();
            if (m_bSpew) {
                Msg("%s writing start offset %d\n", m_Path.ToString().Get(), nOffset);
            }
            *m_pPackedOffset = nOffset;
        }
    }

    template <typename T>
    void* ResolveComponent() {
        if (m_nStorageType == 1) {
            uint8_t* pComp = static_cast<uint8_t*>(m_pBuffer->GetBasePtr()) + *m_pPackedOffset;
            if (m_bSpew) {
                Msg("%s at offset %lld start of component\n", m_Path.ToString().Get(), static_cast<ptrdiff_t>(pComp - static_cast<uint8_t*>(m_pBuffer->GetBasePtr())));
            }
            return pComp;
        }
        return FindEntityComponent<T>(static_cast<CEntityInstance*>(m_pBuffer->GetBasePtr()));
    }
};
static_assert(sizeof(CComponentAccessor) == 0x40, "CComponentAccessor size");

class IPredictionCopyDataOps {
public:
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0;
    virtual int CompareData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0;
    virtual void DescribeData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0;
    virtual FieldFindResult_t FindField(const char* pszFieldName, datamap_t* pMap, void* pObject) = 0;
};

template <typename T>
class CComponentPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    // client.dll:0x610370 (586 B)
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CComponentAccessor src(pPath, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CComponentAccessor dst(pPath, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);
        dst.WriteStartOffset();
        pCtx->m_pCopy->TransferData(pPath, pMap, dst.ResolveComponent<T>(), src.ResolveComponent<T>());
    }

    // client.dll:0x6105c0 (551 B)
    virtual int CompareData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CComponentAccessor src(pPath, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CComponentAccessor dst(pPath, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);
        pCtx->m_pCopy->CompareData(pPath, 0, pMap, dst.ResolveComponent<T>(), src.ResolveComponent<T>());
        return 1;
    }

    // client.dll:0x6107f0 (838 B)
    virtual void DescribeData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CComponentAccessor src(pPath, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CComponentAccessor dst(pPath, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);
        if (dst.ResolveComponent<T>() && src.ResolveComponent<T>()) {
            pCtx->m_pCopy->DescribeData(pPath, 0, pMap, dst.ResolveComponent<T>(), src.ResolveComponent<T>());
        }
    }

    // client.dll:0x610c70 (134 B)
    virtual FieldFindResult_t FindField(const char* pszFieldName, datamap_t* pMap, void* pObject) override {
        T* pComp = FindEntityComponent<T>(static_cast<CEntityInstance*>(pObject));
        if (!pComp) {
            FieldFindResult_t empty = { nullptr, nullptr };
            return empty;
        }
        return FindFieldInDataMap(pszFieldName, pMap, pComp);
    }
};

template class CComponentPredictionCopyDataOps<CBodyComponentBaseAnimating>;

// Additional internal callers so LTCG keeps CPredictionCopy::CompareData/DescribeData
// out-of-line while stripping their unused 3rd parameter (nUnusedFlags in r8).
extern "C" {
__declspec(dllexport) void CallCompareA(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 1, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallCompareB(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 2, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallCompareC(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->CompareData(pPath, 3, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallDescribeA(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->DescribeData(pPath, 1, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallDescribeB(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->DescribeData(pPath, 2, pMap, pDst, pSrc);
}
__declspec(dllexport) void CallDescribeC(CPredictionCopy* pCopy, const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc) {
    pCopy->DescribeData(pPath, 3, pMap, pDst, pSrc);
}
}
