// src: public Source SDK 2013 econ_item_view.cpp; RTTI .?AVC_EconItemView@@ (client.dll:0xeba138),
//      .?AVCEconItemAttributeIterator_EconItemViewWrapper@@ (client.dll:0xeba238);
//      server counterpart work/src/tus/econ_item_view_attributes.cpp.
// Reconstructed Source 2 client C_EconItemView::IterateAttributes (client.dll:0x932410, 808 B, 5 chunks).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include /Iwork/include/source2

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/econ_item_def_attributes.h"
#include "source2/gcsdk_shared_object_cache.h"

class IClientEngineDemoCheck {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual bool IsPlayingDemo(); // slot 26 (+0xd0)
};
extern IClientEngineDemoCheck* g_pClientEngineDemo; // src: client.dll:0x118e828

struct CClientPlayerInventory {
    void* m_pVtbl;           // +0x00
    GCSDK::SOID_t m_OwnerID; // +0x08

    GCSDK::SOID_t GetOwner() const { return m_OwnerID; }
    CEconAttrSOCData* GetSOCDataForItem(uint64_t ulItemID); // src: client.dll:0x8f5f70
};

class IClientEconInventoryMgr {
public:
    virtual void Im00(); virtual void Im01(); virtual void Im02(); virtual void Im03();
    virtual void Im04(); virtual void Im05(); virtual void Im06(); virtual void Im07();
    virtual void Im08(); virtual void Im09(); virtual void Im10(); virtual void Im11();
    virtual void Im12(); virtual void Im13(); virtual void Im14(); virtual void Im15();
    virtual void Im16(); virtual void Im17(); virtual void Im18(); virtual void Im19();
    virtual void Im20(); virtual void Im21(); virtual void Im22(); virtual void Im23();
    virtual void Im24(); virtual void Im25(); virtual void Im26(); virtual void Im27();
    virtual void Im28(); virtual void Im29(); virtual void Im30(); virtual void Im31();
    virtual void Im32(); virtual void Im33(); virtual void Im34(); virtual void Im35();
    virtual void Im36(); virtual void Im37(); virtual void Im38(); virtual void Im39();
    virtual CClientPlayerInventory* GetInventoryForAccount(uint32_t unAccountID, bool bCreate); // slot 40 (+0x140)
    virtual void Im41(); virtual void Im42();
    virtual CClientPlayerInventory* GetLocalInventory(); // slot 43 (+0x158)
};
extern IClientEconInventoryMgr g_ClientEconInventoryMgr; // src: client.dll:0x10aef80

inline void CAttributeList::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    for (int i = 0; i < m_Attributes.Count(); ++i) {
        const CEconItemAttribute* pAttribute = &m_Attributes[i];
        const CEconItemAttributeDefinition* pAttrDef = pAttribute->GetStaticData();
        if (!pAttrDef) {
            continue;
        }
        const ISchemaAttributeType* pAttrType = pAttrDef->m_pAttrType;
        attribute_data_union_t value;
        value.asFloat = pAttribute->m_flValue;
        if (!pAttrType->OnIterateAttributeValue(pIterator, pAttrDef, value)) {
            return;
        }
    }
}

class CEconItemAttributeIterator_EconItemViewWrapper : public IEconItemAttributeIterator {
public:
    CEconItemAttributeIterator_EconItemViewWrapper(const CAttributeList* pAttrList, IEconItemAttributeIterator* pIterator)
        : m_pAttrList(pAttrList), m_pIterator(pIterator) {}

    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, float value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const uint64_t& value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_String& value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_ItemDynamicRecipeComponent& value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_Socket& value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const Vector& value) override { return OnIterateAttributeValueInternal(pAttrDef, value); }

private:
    template <typename T>
    bool OnIterateAttributeValueInternal(const CEconItemAttributeDefinition* pAttrDef, const T& value) {
        if (m_pAttrList->GetAttributeByID(pAttrDef->GetDefinitionIndex())) {
            return true;
        }
        return m_pIterator->OnIterateAttributeValue(pAttrDef, value);
    }

    const CAttributeList* m_pAttrList;       // +0x08
    IEconItemAttributeIterator* m_pIterator; // +0x10
};

class CEconItemViewClient : public CEconItemView {
public:
    // forceinline: C_EconItemView::GetSOCData inlined into IterateAttributes (client.dll:0x932410)
    __forceinline CEconAttrSOCData* GetClientSOCData() const {
        if (m_pSOCData) {
            return m_pSOCData;
        }
        IClientEconInventoryMgr* pMgr = &g_ClientEconInventoryMgr;
        if (!g_pClientEngineDemo->IsPlayingDemo()) {
            if (pMgr->GetLocalInventory()->GetOwner().GetAccountID() == static_cast<uint32_t>(m_iAccountID)) {
                return pMgr->GetLocalInventory()->GetSOCDataForItem(GetItemID().m_ulID);
            }
        }
        CClientPlayerInventory* pInv = pMgr->GetInventoryForAccount(static_cast<uint32_t>(m_iAccountID), true);
        if (pInv) {
            return pInv->GetSOCDataForItem(GetItemID().m_ulID);
        }
        return nullptr;
    }

    void IterateAttributes(IEconItemAttributeIterator* pIterator) const override; // client.dll:0x932410 (808 B)
};

// client.dll:0x932410 (808 B, 5 chunks)
void CEconItemViewClient::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    const CAttributeList* pAttrList = GetAttributeList();
    if (pAttrList) {
        pAttrList->IterateAttributes(pIterator);
    }

    CEconItemAttributeIterator_EconItemViewWrapper iteratorWrapper(pAttrList, pIterator);
    const CEconAttrSOCData* pEconItem = GetClientSOCData();
    if (pEconItem) {
        pEconItem->IterateAttributes(&iteratorWrapper);
    } else if (GetStaticData()) {
        GetStaticData()->IterateAttributes(&iteratorWrapper);
    }
}
