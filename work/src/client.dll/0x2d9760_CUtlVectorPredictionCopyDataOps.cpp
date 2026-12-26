// src: RTTI (.?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@_NVNetworkVar_m_PredNetBoolVariables@CAnimGraphNetworkedVariables@@$0?0@@$05@@,
//            .?AV?$CUtlVectorPredictionCopyDataOps@V?$CNetworkUtlVectorBase@V?$CHandle@VC_BaseCombatWeapon@@@@VNetworkVar_m_hMyWeapons@C_BaseCombatCharacter@@$0?0@@$0N@@@)
// Reconstructed Source 2 CUtlVectorPredictionCopyDataOps<VecT, FieldType> methods:
//   - client.dll:0x2d9760..0x2d989c (316 B coalesced 4-chunk CHAININFO) ComputePackedSize()
//   - client.dll:0x2d98c0..0x2d9958 (152 B)                              FindField()
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>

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

struct flattened_field_group_t {
    int32_t m_nCount;
    void* m_pMemory;
    int32_t m_nAllocCount;
    int32_t m_nGrowSize;
    int32_t m_nPackedSize;
    int32_t m_nPackedStartOffset;
};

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

struct datamap_t {
    typedescription_t* dataDesc;
    int32_t dataNumFields;
    const char* dataClassName;
    datamap_t* baseMap;
    int32_t m_nPackedSize;
    optimized_datamap_t* m_pOptimizedDataMap;
    void* m_pExtra;
};

struct CDataMapOptimizer {
    datamap_t* m_pRootMap;
    bool m_bForceRebuild;

    void Optimize(datamap_t* pMap); // src: client.dll:0x31ad30
};

struct FieldFindResult_t {
    const typedescription_t* m_pFieldDesc;
    void* m_pFieldPtr;
};

extern FieldFindResult_t FindFieldInDataMap(const char* pszFieldName, datamap_t* pMap, void* pObject); // src: client.dll:0x319a90

class IPredictionCopyDataOps {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObject, void* pField) = 0;
    virtual FieldFindResult_t FindField(const char* pszFieldName, datamap_t* pMap, void* pObject, void* pField) = 0;
};

template <typename T>
struct CUtlVectorBase {
    using ElemType = T;
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    int32_t Count() const { return m_Size; }
    T* Base() { return m_pMemory; }
};

struct Vector3f { float x, y, z; };
struct Quaternion4f { float x, y, z, w; };

inline int32_t ComputeDataMapPackedSize(datamap_t* pMap, void* pObject) {
    if (!pMap->m_pOptimizedDataMap) {
        CDataMapOptimizer opt;
        opt.m_pRootMap = pMap;
        opt.m_bForceRebuild = false;
        opt.Optimize(pMap);
    }
    optimized_datamap_t* pOpt = pMap->m_pOptimizedDataMap;
    int32_t nSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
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

template <typename VecT>
class CUtlVectorPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    virtual void v0() override {}
    virtual void v1() override {}
    virtual void v2() override {}

    // client.dll:0x2d9760..0x2d989c (316 B coalesced CHAININFO)
    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObject, void* pField) override {
        (void)pObject;
        VecT* pVec = static_cast<VecT*>(pField);
        if (!pMap) {
            return pVec->Count() * static_cast<int32_t>(sizeof(typename VecT::ElemType));
        }
        int32_t nTotal = 0;
        for (int32_t i = 0; i < pVec->Count(); ++i) {
            nTotal += ComputeDataMapPackedSize(pMap, &pVec->Base()[i]);
        }
        return nTotal;
    }

    // client.dll:0x2d98c0..0x2d9958 (152 B)
    virtual FieldFindResult_t FindField(const char* pszFieldName, datamap_t* pMap, void* pObject, void* pField) override {
        (void)pObject;
        if (pMap) {
            VecT* pVec = static_cast<VecT*>(pField);
            for (int32_t i = 0; i < pVec->Count(); ++i) {
                FieldFindResult_t res = FindFieldInDataMap(pszFieldName, pMap, &pVec->Base()[i]);
                if (res.m_pFieldDesc) {
                    return res;
                }
            }
        }
        FieldFindResult_t empty = { nullptr, nullptr };
        return empty;
    }
};

template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<bool>>;
template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<int32_t>>;
template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<uint64_t>>;
template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<Vector3f>>;
template class CUtlVectorPredictionCopyDataOps<CUtlVectorBase<Quaternion4f>>;
