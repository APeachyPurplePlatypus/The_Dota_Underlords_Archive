// src: public Source 2 SDK entity2/entitysystem.h EntityInstanceByNameIter_t::First & Next;
//      server.dll:0xb26d30 / client.dll:0xa54820 (First, 451 B x2, 1 chunk),
//      server.dll:0xb2a500 / client.dll:0xa58130 (Next, 497 B x2, 1 chunk).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/entity_identity_wildcard.h"
#include "source2/entity_instance_iter.h"

// 1. EntityInstanceByNameIter_t::Next (server.dll:0xb2a500 / client.dll:0xa58130, 497 B x2, 1 chunk)
CEntityInstance* EntityInstanceByNameIter_t::Next() {
    if (m_pProceduralEnt) {
        if (!m_pCurrentEntity) {
            if (!m_pFilter || m_pFilter->ShouldFindEntity(m_pProceduralEnt)) {
                m_pCurrentEntity = m_pProceduralEnt->m_pEntity;
            }
        } else {
            m_pCurrentEntity = nullptr;
        }
    } else if (m_pEntityHandles) {
        if (!m_pCurrentEntity) {
            m_nCurEntHandle = m_nNumEntHandles - 1;
        } else {
            --m_nCurEntHandle;
        }
        while (m_nCurEntHandle >= 0) {
            m_pCurrentEntity = LookupHandleIdentity((*m_pEntityHandles)[m_nCurEntHandle]);
            if (!IsBeingDeleted(m_pCurrentEntity)) {
                if ((!m_pFilter || m_pFilter->ShouldFindEntity(reinterpret_cast<CEntityInstance*>(m_pCurrentEntity->m_pInstance))) &&
                    (m_hSpawnGroup == 0 || m_hSpawnGroup == GetCurrentInstance()->m_worldGroupId)) {
                    return GetCurrentInstance();
                }
            }
            --m_nCurEntHandle;
        }
        m_pCurrentEntity = nullptr;
    } else if (m_pszEntityName) {
        const CConcreteEntityList& list = g_pEntitySystem->m_EntityList;
        if (m_pCurrentEntity) {
            m_pCurrentEntity = m_pCurrentEntity->m_pNext;
        } else if (m_eIterType == ENTITY_ITER_OVER_ACTIVE) {
            m_pCurrentEntity = list.m_pFirstActiveEntity;
        } else {
            m_pCurrentEntity = list.m_dormantList.m_pHead;
        }
        while (m_pCurrentEntity) {
            if (!IsBeingDeleted(m_pCurrentEntity) && m_pCurrentEntity->m_name &&
                static_cast<const CEntityIdentityWildcard*>(m_pCurrentEntity)->BMatchesName(m_pszEntityName) &&
                PassesFilters()) {
                break;
            }
            m_pCurrentEntity = m_pCurrentEntity->m_pNext;
        }
    }

    return GetCurrentInstance();
}

// 2. EntityInstanceByNameIter_t::First (server.dll:0xb26d30 / client.dll:0xa54820, 451 B x2, 1 chunk)
CEntityInstance* EntityInstanceByNameIter_t::First() {
    m_pCurrentEntity = nullptr;
    return Next();
}
