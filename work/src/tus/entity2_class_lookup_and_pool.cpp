// src: public Source 2 SDK entity2/entitysystem.h & public/tier1/utlsymbollarge.h:261;
//      CEntitySystem::ClearStringPool (server.dll:0xb26fe0 / client.dll:0xa54ad0, 486 B x2),
//      CEntitySystem::FindClassByName (server.dll:0xb25fe0 / client.dll:0xa53b50, 438 B x2),
//      CEntitySystem::FindClassByCPPName (server.dll:0xb261a0 / client.dll:0xa53d10, 455 B x2),
//      CEntitySystem::BuildComponentsFromDataMap (server.dll:0xb24010 / client.dll:0xa51b80, 737 B x2).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <string.h>

#include "source2/entity_class_init.h"
#include "source2/entity_common.h"
#include "source2/entity_component_helper.h"
#include "source2/entity_instance_iter.h"
#include "source2/predictioncopy.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"
#include "source2/vscript/script_scope.h"

// src: work/src/tus/tier1_stringpool_block.cpp (server.dll:0xbeec30, host.dll:0x2a4c10)
class CUtlStringPoolBlock {
public:
    void Purge();
};

// src: work/src/tus/entity2_script_class_names.cpp (server.dll:0xb1b2d0, 0xb1b500, 0xb1b730)
class CEntityScriptClassNames : public CScriptScope {
public:
    uint64_t m_nUnreferenced18;
    HSCRIPT m_hScriptFunc_GetScriptClassForDesignerName;
    bool GetScriptClassForDesignerName(CUtlString* pResult, const char* const& pszName);
    HSCRIPT m_hScriptFunc_GetDesignerNameForScriptClass;
    bool GetDesignerNameForScriptClass(CUtlString* pResult, const char* const& pszName);
    HSCRIPT m_hScriptFunc_GetNativeClassForScriptClass;
    bool GetNativeClassForScriptClass(CUtlString* pResult, const char* const& pszName);
};

extern uint32_t g_nEntityStringPoolGen;                  // src: server.dll:0x12538b0; guess: name
extern CEntityScriptClassNames g_EntityScriptClassNames; // src: server.dll:0x1253aa0; guess: name
extern void CEntityClass_ReallocPooledStrings(CEntityClass* pClass); // src: work/src/server.dll/0xb33870_CEntityClass_ReallocPooledStrings.cpp

// src: public Source 2 SDK public/tier1/utlsymbollarge.h:261 (CUtlSymbolTableLargeBase::RemoveAll)
inline void CEntityNameSymbolTable::RemoveAll() {
    CThreadMutex* pMutex = reinterpret_cast<CThreadMutex*>(&m_Mutex);
    pMutex->Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlsymbollarge.h", 261);
    if (m_nHashElements != 0) {
        HashEntry_t* pBuckets = static_cast<HashEntry_t*>(m_pHashTable);
        int nRemaining = m_nHashElements;
        for (int i = m_nHashBuckets - 1; i >= 0; --i) {
            if (pBuckets[i].m_nHash >= 0) {
                pBuckets[i].m_nHash = static_cast<int32_t>(0x80000000u);
                if (--nRemaining == 0) {
                    break;
                }
            }
        }
        m_nHashElements = 0;
    }
    m_vecStrings.m_Size = 0;
    reinterpret_cast<CUtlStringPoolBlock*>(&m_pPoolHead)->Purge();
    pMutex->Unlock();
}

// 1. CEntitySystem::ClearStringPool (server.dll:0xb26fe0 / client.dll:0xa54ad0, 486 B x2, 3 chunks)
void CEntitySystem::ClearStringPool() {
    static_cast<CEntityNameSymbolTable&>(m_SymbolTable).RemoveAll();
    ++g_nEntityStringPoolGen;

    typedef CUtlMap<CUtlSymbolLarge, CUtlVector<CEntityHandle>*, uint16_t> EntityNamesMap_t;
    reinterpret_cast<EntityNamesMap_t*>(&m_entityNames)->PurgeAndDeleteElements();

    typedef CUtlMap<const char*, CEntityClass*, uint16_t> ClassMap_t;
    ClassMap_t& classMap = *reinterpret_cast<ClassMap_t*>(&m_entClassesByCPPClassname);
    for (uint16_t i = classMap.FirstInorder(); i != classMap.InvalidIndex(); i = classMap.NextInorder(i)) {
        CEntityClass_ReallocPooledStrings(classMap.Element(i));
    }
}

// 2. CEntitySystem::FindClassByName (server.dll:0xb25fe0 / client.dll:0xa53b50, 438 B x2, 1 chunk)
CEntityClass* CEntitySystemNameLookup::FindClassByName(const char* pszClassName, CUtlString* pOutOrigName) {
    if (!pszClassName || !pszClassName[0]) {
        return nullptr;
    }

    typedef CUtlMap<const char*, CEntityClass*, uint16_t> ClassMap_t;
    ClassMap_t& classMap = *reinterpret_cast<ClassMap_t*>(&m_entClassesByClassname);
    uint16_t idx = classMap.FindKey(pszClassName);
    if (idx != classMap.InvalidIndex()) {
        if (pOutOrigName) {
            pOutOrigName->Clear();
        }
        return classMap[idx];
    }

    if (g_pScriptVM && g_EntityScriptClassNames.m_hScope) {
        CUtlString strLocal;
        if (!pOutOrigName) {
            pOutOrigName = &strLocal;
        }
        if (g_EntityScriptClassNames.GetScriptClassForDesignerName(pOutOrigName, pszClassName)) {
            if (!pOutOrigName->IsEmpty()) {
                CEntityClass* pClass =
                    static_cast<CEntitySystemNameLookup*>(g_pEntitySystem)->FindClassByCPPName(pOutOrigName->m_pString, nullptr);
                if (!pClass) {
                    pOutOrigName->Clear();
                }
                return pClass;
            }
        }
    }

    if (pOutOrigName) {
        pOutOrigName->Clear();
    }
    return nullptr;
}

// 3. CEntitySystem::FindClassByCPPName (server.dll:0xb261a0 / client.dll:0xa53d10, 455 B x2, 4 chunks)
CEntityClass* CEntitySystemNameLookup::FindClassByCPPName(const char* pszClassName, CUtlString* pOutOrigName) {
    if (!pszClassName || !pszClassName[0]) {
        return nullptr;
    }

    typedef CUtlMap<const char*, CEntityClass*, uint16_t> ClassMap_t;
    ClassMap_t& classMap = *reinterpret_cast<ClassMap_t*>(&m_entClassesByCPPClassname);
    uint16_t idx = classMap.FindKey(pszClassName);
    if (idx != classMap.InvalidIndex()) {
        if (pOutOrigName) {
            pOutOrigName->Clear();
        }
        return classMap[idx];
    }

    CEntityClass* pClass = nullptr;
    if (g_pScriptVM && g_EntityScriptClassNames.m_hScope) {
        CUtlString strAlias;
        if (g_EntityScriptClassNames.GetNativeClassForScriptClass(&strAlias, pszClassName)) {
            if (!strAlias.IsEmpty() && strcmp(strAlias.m_pString, pszClassName) != 0) {
                pClass = static_cast<CEntitySystemNameLookup*>(g_pEntitySystem)->FindClassByCPPName(strAlias.m_pString, nullptr);
                if (pOutOrigName) {
                    *pOutOrigName = pszClassName;
                }
            }
        }
    }

    if (!pClass && pOutOrigName) {
        pOutOrigName->Clear();
    }
    return pClass;
}

// 4. CEntitySystem::BuildComponentsFromDataMap (server.dll:0xb24010 / client.dll:0xa51b80, 737 B x2, 3 chunks)
void CEntitySystemBuild::BuildComponentsFromDataMap(
    CEntityClass* pClass,
    bool* pSeenComponents,
    const datamap_t* pDataMap,
    size_t nBaseOffset,
    int* pHelperCount,
    CEntityClass::ComponentHelper_t* pHelpers)
{
    for (int i = 0; i < pDataMap->dataNumFields; ++i) {
        const typedescription_t* pField = &pDataMap->dataDesc[i];
        if (pField->m_FieldType != 11 || !pField->m_pEmbeddedMap || static_cast<bool>(pField->m_nFlags & 0x40000)) {
            continue;
        }

        const char* pszRaw = pField->m_pEmbeddedMap->dataClassName;
        const char* pszLookup = (pszRaw[0] == 'C') ? (pszRaw + 1) : pszRaw;
        typedef CUtlMap<const char*, CEntityComponentHelper*, unsigned short> HelperMap_t;
        HelperMap_t& mapHelpers = *reinterpret_cast<HelperMap_t*>(&m_entityComponentHelpers);
        int iHelper = mapHelpers.FindKey(pszLookup);
        if (iHelper == mapHelpers.InvalidIndex()) {
            continue;
        }

        const char* pszCompName = pField->m_pEmbeddedMap->dataClassName;
        bool bOverridden = false;
        for (const CEntityClass* pCurClass = pClass; pCurClass && !bOverridden; pCurClass = pCurClass->GetBaseClass()) {
            const EntClassComponentOverride_t* pOverride = pCurClass->m_pComponentOverrides;
            if (pOverride) {
                for (; pOverride->pszBaseComponent && !bOverridden; ++pOverride) {
                    if (strcmp(pszCompName, pOverride->pszBaseComponent) == 0) {
                        const char* pszOvrRaw = pOverride->pszOverrideComponent;
                        const char* pszOvr = (pszOvrRaw[0] == 'C') ? (pszOvrRaw + 1) : pszOvrRaw;
                        iHelper = mapHelpers.FindKey(pszOvr);
                        pszCompName = pOverride->pszOverrideComponent;
                        bOverridden = true;
                    }
                }
            }
        }

        BuildComponentRecursive(
            pClass,
            pSeenComponents,
            pszCompName,
            nBaseOffset + static_cast<size_t>(pField->m_nRawOffset),
            pHelperCount,
            pHelpers,
            nullptr,
            iHelper);
    }
}
