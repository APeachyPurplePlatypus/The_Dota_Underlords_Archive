// src: RTTI .?AV?$CComponentPredictionCopyDataOps@V<Component>@@@@ (client.dll), slot 3 (ComputePackedSize) of the four instances:
//   - client.dll:0x610b40 (292 B, 5 chunks) CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimating>::ComputePackedSize
//   - client.dll:0x6117d0 (292 B, 5 chunks) CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimatingOverlay>::ComputePackedSize
//   - client.dll:0x613440 (292 B, 5 chunks) CComponentPredictionCopyDataOps<CBodyComponentBaseModelEntity>::ComputePackedSize
//   - client.dll:0x7e7070 (292 B, 5 chunks) CComponentPredictionCopyDataOps<CBodyComponentPoint>::ComputePackedSize
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "source2/predictioncopy.h"
#include "source2/entity_class_init.h"

class C_BodyComponentBaseAnimating;
class C_BodyComponentBaseAnimatingOverlay;
class CBodyComponentBaseModelEntity;
class CBodyComponentPoint;

// guess: name; the place of a component class in CEntityClass::m_ComponentOffsets
template <typename COMPONENT>
struct EntityComponentIndex {
    static int s_nIndex; // src: client.dll:0x10ae740, 0x10ae7c0, 0x10ae840, 0x10a97c0
};

#define NO_COMPONENT_OFFSET 0xffff // guess: name

template <typename COMPONENT>
inline COMPONENT* GetComponent(CEntityInstance* pEntity) {
    CEntityIdentity* pIdentity = pEntity->m_pEntity;
    CBaseEntity* pInstance = pIdentity->m_pInstance;
    if (!pInstance)
        return nullptr;
    uint16_t nOffset = static_cast<CEntityClass*>(pIdentity->m_pClass)->m_ComponentOffsets[EntityComponentIndex<COMPONENT>::s_nIndex].m_nOffset;
    if (nOffset == NO_COMPONENT_OFFSET)
        return nullptr;
    return *reinterpret_cast<COMPONENT**>(reinterpret_cast<uint8_t*>(pInstance) + nOffset);
}

inline int32_t ComputeComponentDataMapPackedSize(datamap_t* pMap, void* pObj) {
    if (pMap && !pMap->m_pOptimizedDataMap) {
        PrepareDataMap(pMap);
    }
    int32_t nSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
    const CUtlVector<optimized_field_t>& fields = pMap->m_pOptimizedDataMap->m_CustomFields;
    for (int32_t i = 0; i < fields.Count(); ++i) {
        const optimized_field_t& field = fields[i];
        if ((field.m_nFlags & 0x200) == 0 && field.m_FieldType == 11) {
            void* pFieldPtr = static_cast<uint8_t*>(pObj) + field.m_nFieldOffset;
            if (field.m_pPredOps) {
                int32_t nSub = field.m_pPredOps->ComputePackedSize(field.m_pSubMap, pObj, pFieldPtr);
                nSize += ((nSub + 3) / 4) * 4;
            }
        }
    }
    return nSize > 4 ? nSize : 4;
}

template <typename COMPONENT>
class CComponentPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    void TransferData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) override;
    int CompareData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) override;
    void DescribeData() override;
    int32_t ComputePackedSize(datamap_t* pMap, void* pObj, void* pField) override {
        (void)pField;
        COMPONENT* pComp = GetComponent<COMPONENT>(static_cast<CEntityInstance*>(pObj));
        if (!pComp)
            return 0;
        return ComputeComponentDataMapPackedSize(pMap, pComp);
    }
    FindFieldResult_t FindField(const void*, datamap_t*, void*, void*) override;
};

template int32_t CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimating>::ComputePackedSize(datamap_t*, void*, void*);        // client.dll:0x610b40
template int32_t CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimatingOverlay>::ComputePackedSize(datamap_t*, void*, void*); // client.dll:0x6117d0
template int32_t CComponentPredictionCopyDataOps<CBodyComponentBaseModelEntity>::ComputePackedSize(datamap_t*, void*, void*);       // client.dll:0x613440
template int32_t CComponentPredictionCopyDataOps<CBodyComponentPoint>::ComputePackedSize(datamap_t*, void*, void*);                 // client.dll:0x7e7070
