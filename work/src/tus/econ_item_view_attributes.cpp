// src: public Source SDK 2013 econ_item_view.cpp; RTTI .?AVCEconItemView@@ (vtable server.dll:0xf96c08),
//      .?AVCEconItemAttributeIterator_EconItemViewWrapper@@ (vtable server.dll:0xf96b98).
#include "source2/econ_item_def_attributes.h"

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

// Passes on the attributes of the item behind the view that the view's own list does not override.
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

// server.dll:0x9c7a20 (680 B)
void CEconItemView::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    // the view's own list first: its values override those of the item
    const CAttributeList* pAttrList = GetAttributeList();
    if (pAttrList) {
        pAttrList->IterateAttributes(pIterator);
    }

    CEconItemAttributeIterator_EconItemViewWrapper iteratorWrapper(pAttrList, pIterator);
    const CEconAttrSOCData* pEconItem = GetSOCData();
    if (pEconItem) {
        pEconItem->IterateAttributes(&iteratorWrapper);
    } else if (GetStaticData()) {
        GetStaticData()->IterateAttributes(&iteratorWrapper);
    }
}
