// entity2/entitysystem.cpp: an entity is taken apart and its identity given back
// server.dll:0xb24900 (195 B) DestructEntity, 0xb24300 (199 B) FreeEntity
// src: disassembly; types of the public Source 2 SDK entity2/entityclass.h and entityidentity.h
#include "source2/entity_class_init.h"
#include "source2/entity_common.h"
#include "source2/entity_component_helper.h"

extern bool g_bDestructingEntity; // src: server.dll:0x12538b8 guess: name; set around the destructor and the release of the memory

void CEntitySystem::DestructEntity(CEntityInstance* pEntity, bool bSkipDestructor) {
    CEntityIdentity* pIdentity = pEntity->m_pEntity;
    CEntityClass* pClass = static_cast<CEntityClass*>(pIdentity->m_pClass);
    if (pClass->HasComponents()) {
        for (int i = pClass->m_AllHelpers.Count() - 1; i >= 0; i--) {
            CEntityComponentHelper* pHelper = pClass->m_AllHelpers[i].m_pComponentHelper;
            if (pHelper->m_nReserved08 & 2)
                pHelper->DestroyComponent(pIdentity, reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pEntity) + pClass->m_AllHelpers[i].m_nOffset));
        }
    }

    g_bDestructingEntity = true;
    if (!bSkipDestructor)
        pClass->DestructInstance(pEntity);
    pClass->FreeInstance(pEntity);
    g_bDestructingEntity = false;
    pIdentity->m_pInstance = nullptr;
}

void CEntitySystem::FreeEntity(CEntityInstance* pEntity) {
    CEntityIdentity* pIdentity = pEntity->m_pEntity;
    DestructEntity(pEntity, false);
    pIdentity->ReleaseAttachedData(false);
    m_EntityList.FreeIdentity(pIdentity, true);
}
