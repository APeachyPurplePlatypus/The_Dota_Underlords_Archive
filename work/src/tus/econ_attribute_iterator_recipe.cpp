// server.dll:0x9d73e0, client.dll:0x92c260 (189 B): the iterator that copies the recipe component of an item out
// src: RTTI .?AV?$CAttributeIterator_GetTypedAttributeValue@VCAttribute_ItemDynamicRecipeComponent@@V1@@@ (vtable server.dll:0xf958a0, slot 3);
//      public Source SDK econ_item_interface.h; econ_gcmessages.proto (Clear is expanded, MergeFrom 0x5c1840 is called)
#include "source2/econ_item_def_attributes.h"
#include "econ_gcmessages.pb.cc"

// The message form, next to those for CAttribute_String and CAttribute_Socket in econ_item_def_attributes.h
template <>
class CAttributeIterator_GetTypedAttributeValue<CAttribute_ItemDynamicRecipeComponent, CAttribute_ItemDynamicRecipeComponent>
    : public IEconItemAttributeIterator {
public:
    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_ItemDynamicRecipeComponent& value) override;

private:
    const CEconItemAttributeDefinition* m_pAttrDef;     // +0x08
    CAttribute_ItemDynamicRecipeComponent* m_outpValue; // +0x10
    bool m_bFound;                                      // +0x18
};

bool CAttributeIterator_GetTypedAttributeValue<CAttribute_ItemDynamicRecipeComponent, CAttribute_ItemDynamicRecipeComponent>::OnIterateAttributeValue(
    const CEconItemAttributeDefinition* pAttrDef, const CAttribute_ItemDynamicRecipeComponent& value) {
    if (m_pAttrDef == pAttrDef) {
        m_bFound = true;
        m_outpValue->CopyFrom(value);
    }
    return !m_bFound;
}
