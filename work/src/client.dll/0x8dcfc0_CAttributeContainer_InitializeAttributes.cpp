// game/shared/econ/attribute_manager.cpp
// src: RTTI CAttributeManager and CAttributeContainer slot 6; body = public TF2 SDK InitializeAttributes.
//      Server copy: work/src/server.dll/0x9938b0_CAttributeManager_InitializeAttributes.cpp.
#include "include/w193_entity_lookup.h"
#include "source2/entity_handle_parts.h"

// client.dll:0x8dc330
void CAttributeManager::InitializeAttributes(C_BaseEntity* pEntity) {
    // CNetworkHandle assignment: the entities are compared, not the handle values
    CHandle<C_BaseEntity> hEntity;
    SetHandlePartsFromEntity(hEntity, pEntity);
    if (EntityListInstance(g_pEntityList, m_hOuter) != EntityListInstance(g_pEntityList, hEntity)) {
        m_hOuter = hEntity;
    }
    m_bPreventLoopback = false;
}

// client.dll:0x8dcfc0 (227 B)
void CAttributeContainer::InitializeAttributes(C_BaseEntity* pEntity) {
    CAttributeManager::InitializeAttributes(pEntity);
    m_Item.m_pAttributeManager = this;
    OnAttributeValuesChanged();
}
