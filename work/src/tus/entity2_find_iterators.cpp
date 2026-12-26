// src: public Source 2 SDK entity2/entitysystem.h; server.dll:0xb1c920, 0xb1ca70, 0xb1cb10 / client.dll:0xa4afc0, 0xb1cc50 (constructors of the entity find
//      iterators)

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY // the names are copied through registers, as with the SDK's copy constructor
#include "source2/entity_instance_iter.h"

static const char k_chProceduralName = '!'; // "!activator", "!player" ...
static const char k_chWildcard = '*';

EntityInstanceByNameIter_t::EntityInstanceByNameIter_t(const CUtlSymbolLarge& iszName, CEntityInstance* pSearchingEntity,
                                                       CEntityInstance* pActivator, CEntityInstance* pCaller, IEntityFindFilter* pFilter,
                                                       EntityIterType_t eIterType)
    : EntityInstanceIter_t(pFilter, eIterType) {
    const char* pszName = iszName.String();
    if (pszName[0] == k_chProceduralName) {
        m_pszEntityName = nullptr;
        m_pEntityHandles = nullptr;
        m_pProceduralEnt = g_pEntitySystem->FindEntityProcedural(pszName, pSearchingEntity, pActivator, pCaller);
        m_nCurEntHandle = 0;
        m_nNumEntHandles = 0;
        return;
    }

    m_pProceduralEnt = nullptr;
    if (!strchr(pszName, k_chWildcard) && m_eIterType != ENTITY_ITER_OVER_DORMANT) {
        StartWithHandles(iszName);
    } else {
        m_pszEntityName = pszName;
        m_pEntityHandles = nullptr;
        m_nCurEntHandle = 0;
        m_nNumEntHandles = 0;
    }
}

EntityInstanceByNameIter_t::EntityInstanceByNameIter_t(CEntityInstance* pStart, const CUtlSymbolLarge& iszName,
                                                       CEntityInstance* pSearchingEntity, CEntityInstance* pActivator,
                                                       CEntityInstance* pCaller, IEntityFindFilter* pFilter, EntityIterType_t eIterType)
    : EntityInstanceIter_t(pStart, pFilter, eIterType), m_nCurEntHandle(0), m_nNumEntHandles(0) {
    const char* pszName = iszName.String();
    if (pszName[0] == k_chProceduralName) {
        m_pszEntityName = nullptr;
        m_pEntityHandles = nullptr;
        m_pProceduralEnt = g_pEntitySystem->FindEntityProcedural(pszName, pSearchingEntity, pActivator, pCaller);
    } else {
        m_pszEntityName = pszName;
        m_pEntityHandles = nullptr;
        m_pProceduralEnt = nullptr;
    }
}

EntityInstanceByClassIter_t::EntityInstanceByClassIter_t(const char* szClassName, IEntityFindFilter* pFilter, EntityIterType_t eIterType) {
    m_eIterType = eIterType;
    m_pCurrentEntity = nullptr;
    m_pFilter = pFilter;
    m_hSpawnGroup = 0;
    if (!strchr(szClassName, k_chWildcard) && m_eIterType != ENTITY_ITER_OVER_DORMANT) {
        m_szClassName = nullptr;
        CUtlString strError;
        m_pEntityClass = static_cast<CEntitySystemNameLookup*>(g_pEntitySystem)->FindClassByName(szClassName, &strError);
        if (!strError.IsEmpty()) {
            m_pEntityClass = nullptr;
            m_szClassName = szClassName;
        }
    } else {
        m_pEntityClass = nullptr;
        m_szClassName = szClassName;
    }
}

EntityInstanceByNameIter_t::EntityInstanceByNameIter_t(const char* pszName, CEntityInstance* pSearchingEntity, CEntityInstance* pActivator,
                                                       CEntityInstance* pCaller, IEntityFindFilter* pFilter, EntityIterType_t eIterType)
    : EntityInstanceIter_t(pFilter, eIterType) {
    if (pszName[0] == k_chProceduralName) {
        m_pszEntityName = nullptr;
        m_pEntityHandles = nullptr;
        m_pProceduralEnt = g_pEntitySystem->FindEntityProcedural(pszName, pSearchingEntity, pActivator, pCaller);
        m_nCurEntHandle = 0;
        m_nNumEntHandles = 0;
        return;
    }

    m_pProceduralEnt = nullptr;
    if (!strchr(pszName, k_chWildcard) && m_eIterType != ENTITY_ITER_OVER_DORMANT) {
        CUtlSymbolLarge iszName = static_cast<CEntitySystemNameLookup*>(g_pEntitySystem)->FindPooledString(pszName);
        StartWithHandles(iszName);
    } else {
        m_pszEntityName = pszName;
        m_pEntityHandles = nullptr;
        m_nCurEntHandle = 0;
        m_nNumEntHandles = 0;
    }
}
