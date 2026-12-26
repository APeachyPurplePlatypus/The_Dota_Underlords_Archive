// src: RTTI (.?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimating@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimatingOverlay@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VCBodyComponentBaseModelEntity@@@@,
//            .?AV?$CComponentPredictionCopyDataOps@VCBodyComponentPoint@@@@)
// Reconstructed Source 2 CComponentPredictionCopyDataOps<T> virtual methods:
//   - client.dll:0x610370 (586 B, 4 twins)   TransferData()
//   - client.dll:0x610b40 (292 B CHAIN, 4 twins) ComputePackedSize()
//   - client.dll:0x610c70 (134 B, 4 twins)   FindField()
// Compiler: MSVC 14.29 (`--profile valve`)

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
struct optimized_datamap_t;
struct typedescription_t;
class IPredictionCopyDataOps;

struct optimized_field_t {
    uint8_t m_FieldType;
    const char* m_pszFieldName;
    int32_t m_nRawOffset;
    uint16_t m_nFieldSize;
    int32_t m_nFlags;
    const char* m_pszExternalName;
    void* m_pSaveRestoreOps;
    void* m_pInputFunc;
    datamap_t* m_pEmbeddedMap;
    int32_t m_nFieldSizeInBytes;
    float m_flFieldTolerance;
    int32_t m_nFieldOffset;
    int32_t m_nPackedOffset;
    uint16_t m_nOverrideCount;
    IPredictionCopyDataOps* m_pPredOps;
    datamap_t* m_pSubMap;
    void* m_pExtra;
};
static_assert(sizeof(optimized_field_t) == 0x70, "optimized_field_t size");
static_assert(offsetof(optimized_field_t, m_nFlags) == 0x18, "m_nFlags offset");
static_assert(offsetof(optimized_field_t, m_nFieldOffset) == 0x48, "m_nFieldOffset offset");
static_assert(offsetof(optimized_field_t, m_pPredOps) == 0x58, "m_pPredOps offset");
static_assert(offsetof(optimized_field_t, m_pSubMap) == 0x60, "m_pSubMap offset");

struct flattened_field_group_t {
    int32_t m_nCount;
    void* m_pMemory;
    int32_t m_nAllocCount;
    int32_t m_nGrowSize;
    int32_t m_nPackedSize;
    int32_t m_nPackedStartOffset;
};
static_assert(sizeof(flattened_field_group_t) == 0x20, "flattened_field_group_t size");

struct optimized_datamap_t {
    flattened_field_group_t m_Group0;
    flattened_field_group_t m_Group1;
    flattened_field_group_t m_Group2;
    flattened_field_group_t m_Group3;
    flattened_field_group_t m_Group4;
    int32_t m_nCustomFieldCount;
    optimized_field_t* m_pCustomFields;
};
static_assert(offsetof(optimized_datamap_t, m_nCustomFieldCount) == 0xa0, "m_nCustomFieldCount offset");
static_assert(offsetof(optimized_datamap_t, m_pCustomFields) == 0xa8, "m_pCustomFields offset");

struct datamap_t {
    typedescription_t* dataDesc;
    int32_t dataNumFields;
    const char* dataClassName;
    datamap_t* baseMap;
    int32_t m_nPackedSize;
    optimized_datamap_t* m_pOptimizedDataMap;
    void* m_pExtra;
};
static_assert(offsetof(datamap_t, m_nPackedSize) == 0x20, "m_nPackedSize offset");
static_assert(offsetof(datamap_t, m_pOptimizedDataMap) == 0x28, "m_pOptimizedDataMap offset");

struct CDataMapOptimizer {
    datamap_t* m_pRootMap;
    bool m_bForceRebuild;

    void Optimize(datamap_t* pMap); // src: client.dll:0x31ad30
};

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
static_assert(offsetof(PredictionCopyContext_t, m_Src) == 0x10, "m_Src offset");
static_assert(offsetof(PredictionCopyContext_t, m_FieldDesc) == 0x20, "m_FieldDesc offset");
static_assert(offsetof(PredictionCopyContext_t, m_pCopy) == 0x38, "m_pCopy offset");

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
            uint8_t* pBase = static_cast<uint8_t*>(m_pBuffer->GetBasePtr());
            uint8_t* pComp = pBase + *m_pPackedOffset;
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
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObject, void* pField) = 0;
    virtual FieldFindResult_t FindField(const char* pszFieldName, datamap_t* pMap, void* pObject) = 0;
};

inline int32_t ComputeDataMapPackedSize(datamap_t* pMap, void* pObject) {
    if (pMap && !pMap->m_pOptimizedDataMap) {
        CDataMapOptimizer opt;
        opt.m_pRootMap = pMap;
        opt.m_bForceRebuild = false;
        opt.Optimize(pMap);
    }
    int32_t nSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
    optimized_datamap_t* pOpt = pMap->m_pOptimizedDataMap;
    for (int32_t i = 0; i < pOpt->m_nCustomFieldCount; ++i) {
        const optimized_field_t& field = pOpt->m_pCustomFields[i];
        if (!(field.m_nFlags & 0x200) && field.m_FieldType == 0x0b) {
            void* pSubField = reinterpret_cast<uint8_t*>(pObject) + field.m_nFieldOffset;
            if (field.m_pPredOps) {
                int32_t nSub = field.m_pPredOps->ComputePackedSize(field.m_pSubMap, pObject, pSubField);
                nSize += ((nSub + 3) / 4) * 4;
            }
        }
    }
    return (nSize > 4) ? nSize : 4;
}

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

    virtual void v1() override {}
    virtual void v2() override {}

    // client.dll:0x610b40 (292 B CHAININFO)
    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObject, void* pField) override {
        (void)pField;
        T* pComp = FindEntityComponent<T>(static_cast<CEntityInstance*>(pObject));
        if (!pComp) {
            return 0;
        }
        return ComputeDataMapPackedSize(pMap, pComp);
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
