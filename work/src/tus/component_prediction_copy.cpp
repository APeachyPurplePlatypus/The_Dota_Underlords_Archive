// src: RTTI .?AV?$CComponentPredictionCopyDataOps@V<Component>@@@@ (client.dll), slot 6 of the four instances.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// Unproven references: 2 in each function, the index of the component class and the search in one data map (0x319a90).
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

template <typename COMPONENT>
class CComponentPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    FindFieldResult_t FindField(const void* pQuery, datamap_t* pMap, void* pObj, void* pField) override {
        COMPONENT* pComponent = GetComponent<COMPONENT>(static_cast<CEntityInstance*>(pObj));
        if (!pComponent) {
            FindFieldResult_t empty = { nullptr, nullptr };
            return empty;
        }
        return PredictionCopy_FindField(pQuery, pMap, pComponent);
    }
};

template FindFieldResult_t CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimating>::FindField(const void*, datamap_t*, void*, void*);        // client.dll:0x610c70
template FindFieldResult_t CComponentPredictionCopyDataOps<C_BodyComponentBaseAnimatingOverlay>::FindField(const void*, datamap_t*, void*, void*); // client.dll:0x611900
template FindFieldResult_t CComponentPredictionCopyDataOps<CBodyComponentBaseModelEntity>::FindField(const void*, datamap_t*, void*, void*);       // client.dll:0x613570
template FindFieldResult_t CComponentPredictionCopyDataOps<CBodyComponentPoint>::FindField(const void*, datamap_t*, void*, void*);                 // client.dll:0x7e71a0
