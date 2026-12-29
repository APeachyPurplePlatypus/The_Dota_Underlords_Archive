// Clearing the asset modifiers of an item and building its visuals. The two stand together because both destroy the same map: with
// both of them here the compiler calls the map's Purge from BInitVisuals, as the shipped code does (observation about our compile
// units, not a statement about the original file).
// src: str "CUtlMap<unsigned int,CUtlVector<..." node name of the container's tree; callers: the destructor and BInitVisuals of
//      CEconItemDefinition (client.dll:0x8fdeb0, 0x8ff2c0; server.dll:0x9a5840, 0x9a6c50); RTTI .?AVCEconItemDefinition@@;
//      str "visuals" client.dll:0xeb24c0
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h" // before the KeyValues header, which switches the inline operator new off
#include "source2/econ_item_def.h"
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"

// client.dll:0x8e5aa0, server.dll:0x999620 (423 B); its map purge is client.dll:0x921c90, server.dll:0x9cada0 (609 B)
void CAssetModifierContainer::Purge() {
    FOR_EACH_MAP(m_mapModifiers, i) { m_mapModifiers[i]->PurgeAndDeleteElements(); }
    m_mapModifiers.PurgeAndDeleteElements();
}

// server.dll:0x9991e0, client.dll:0x8e5660 (399 B)
void CAssetModifierContainer::Precache(CEntityPrecacheContext* pContext) const {
    FOR_EACH_MAP(m_mapModifiers, i) {
        const ModifierList_t* pModifiers = m_mapModifiers[i];
        if (!pModifiers)
            continue;
        for (int j = 0; j < pModifiers->Count(); ++j) {
            const CAssetModifier* pModifier = pModifiers->Element(j);
            if (pModifier)
                pModifier->Precache(pContext);
        }
    }
}

// server.dll:0x999370, client.dll:0x8e57f0 (683 B). The caller server.dll:0x9ad405 passes a lambda.
void CAssetModifierContainer::ForEachModifier(std::function<void(const CAssetModifier*)> func, const CAssetModifierCriteria* pCriteria) const {
    FOR_EACH_MAP(m_mapModifiers, i) {
        const ModifierList_t* pModifiers = m_mapModifiers[i];
        if (!pModifiers)
            continue;
        for (int j = 0; j < pModifiers->Count(); ++j) {
            const CAssetModifier* pModifier = pModifiers->Element(j);
            if (pModifier && (!pCriteria || pModifier->MatchesCriteria(pCriteria)))
                func(pModifier);
        }
    }
}

// server.dll:0x9997d0, client.dll:0x8e5c50 (505 B). Keeps the list of one type sorted, highest priority first.
void CAssetModifierContainer::AddModifier(CAssetModifier* pModifier) {
    CAssetModifierIndex type(pModifier->GetType());
    unsigned short index = m_mapModifiers.Find(type);
    if (!m_mapModifiers.IsValidIndex(index))
        index = m_mapModifiers.InsertWithDupes(type, new ModifierList_t);

    int16_t nPriority = pModifier->m_nMinPriority;
    ModifierList_t* pModifiers = m_mapModifiers[index];
    int nCount = pModifiers->Count();
    int nPosition = 0;
    for (int i = 0; i < nCount; ++i) {
        if (pModifiers->Element(i)->m_nMinPriority < nPriority)
            break;
        ++nPosition;
    }
    pModifiers->InsertBefore(nPosition, pModifier);
}

// server.dll:0x999b60, client.dll:0x8e5fe0 (399 B)
void CAssetModifierContainer::AddModifiers(const CAssetModifierContainer& source, const CAssetModifierCriteria* pCriteria) {
    FOR_EACH_MAP(source.m_mapModifiers, i) {
        const ModifierList_t* pModifiers = source.m_mapModifiers[i];
        if (!pModifiers)
            continue;
        for (int j = 0; j < pModifiers->Count(); ++j)
            AddModifier(pModifiers->Element(j), pCriteria);
    }
}

// client.dll:0x8ff2c0, server.dll:0x9a6c50 (389 B)
void CEconItemDefinition::BInitVisuals(CEconKeyValues* pRootKV, void* pSchema, void* pErrors) {
    if (m_pVisuals) {
        delete m_pVisuals;
        m_pVisuals = nullptr;
    }
    m_pVisuals = new CEconItemVisuals();
    static CEconKeyValuesSymbol s_symVisuals("visuals");
    CEconKeyValues* pVisualsKV = pRootKV->FindKey(s_symVisuals);
    if (pVisualsKV) {
        m_pVisuals->BInitFromKV(pVisualsKV, pSchema, pErrors);
    }
}

// server.dll:0x9a5840, client.dll:0x8fdeb0 (1,028 B)
// src: RTTI (.?AVCEconItemDefinition@@, vtable server.dll:0xf98230, client.dll:0xeaabd0);
//      public Source SDK 2013 / TF2 econ_item_schema.cpp (CEconItemDefinition::~CEconItemDefinition)
CEconItemDefinition::~CEconItemDefinition() {
    if (m_pKVItem) {
        m_pKVItem->deleteThis();
        m_pKVItem = nullptr;
    }

    delete m_pVisuals;
    m_pVisuals = nullptr;

    delete m_pvecTreasureChestLines;
    delete m_pTool;
    delete m_pBundleInfo;
    delete m_pvecBundleItemNames;

    for (CEconItemAttrEntry* pAttr = m_vecStaticAttributes.Base(), *pEnd = pAttr + m_vecStaticAttributes.Count();
         pAttr != pEnd; ++pAttr) {
        if (pAttr->m_unDefIndex != 0) {
            const CEconItemAttributeDefinition* pAttrDef =
                GetItemSchema()->GetAttributeDefinition(pAttr->m_unDefIndex);
            if (pAttrDef) {
                pAttrDef->m_pAttrType->UnloadEconAttributeValue(&pAttr->m_Value);
            }
        }
    }
}
