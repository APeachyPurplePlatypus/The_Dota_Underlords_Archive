// The iterator over the entities of one class.
// src: server.dll:0xb2a3f0, client.dll:0xa58020

#include "../../include/source2/entity_instance_iter.h"

enum { ENTITY_FLAG_MARKED_FOR_DELETE = 0x200 }; // guess: name (public SDK EF_MARKED_FOR_DELETE)

static inline bool IsMarkedForDelete(const CEntityIdentity* pIdentity) {
    return (pIdentity->m_flags & ENTITY_FLAG_MARKED_FOR_DELETE) != 0;
}

static inline CEntityInstance* GetInstance(const CEntityIdentity* pIdentity) {
    if (!pIdentity) {
        return nullptr;
    }
    return reinterpret_cast<CEntityInstance*>(pIdentity->m_pInstance);
}

CEntityInstance* EntityInstanceByClassIter_t::Next() {
    if (m_pEntityClass) {
        if (!m_pCurrentEntity) {
            m_pCurrentEntity = m_pEntityClass->m_pFirstEntity;
        } else {
            m_pCurrentEntity = m_pCurrentEntity->m_pNextByClass;
        }
        if (m_pFilter) {
            while (m_pCurrentEntity) {
                if (!IsMarkedForDelete(m_pCurrentEntity) &&
                    m_pFilter->ShouldFindEntity(reinterpret_cast<CEntityInstance*>(m_pCurrentEntity->m_pInstance))) {
                    break;
                }
                m_pCurrentEntity = m_pCurrentEntity->m_pNextByClass;
            }
        }
    } else if (m_szClassName) {
        const CConcreteEntityList& list = g_pEntitySystem->m_EntityList;
        if (m_pCurrentEntity) {
            m_pCurrentEntity = m_pCurrentEntity->m_pNext;
        } else if (m_eIterType == ENTITY_ITER_OVER_ACTIVE) {
            m_pCurrentEntity = list.m_pFirstActiveEntity;
        } else {
            m_pCurrentEntity = list.m_dormantList.m_pHead;
        }
        while (m_pCurrentEntity) {
            if (!IsMarkedForDelete(m_pCurrentEntity) && EntityClassMatches(m_pCurrentEntity, m_szClassName)) {
                if (!m_pFilter || m_pFilter->ShouldFindEntity(GetInstance(m_pCurrentEntity))) {
                    break;
                }
            }
            m_pCurrentEntity = m_pCurrentEntity->m_pNext;
        }
    }
    return m_pCurrentEntity ? reinterpret_cast<CEntityInstance*>(m_pCurrentEntity->m_pInstance) : nullptr;
}
