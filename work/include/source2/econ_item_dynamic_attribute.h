#pragma once
// src: public Source SDK 2013 econ_item.h (CEconItem::SetDynamicAttributeValue<T>) and econ_item.cpp (FindDynamicAttributeInternal,
//      AddDynamicAttributeInternal), expanded in server.dll:0x9cd500 and its siblings. The build keeps the DBGFLAG_ASSERT block of the
//      SDK function: the value is read back and both values are written to byte streams, the comparison itself is gone.
#include "econ_item_def_attributes.h"
#include "econ_item_custom_data.h"
#include "econ_schema_attribute_type_base.h"

// the interface hands out 64-bit values by reference
template <>
class CAttributeIterator_GetTypedAttributeValue<uint64_t, uint64_t> : public IEconItemAttributeIterator {
public:
    CAttributeIterator_GetTypedAttributeValue(const CEconItemAttributeDefinition* pAttrDef, uint64_t* outpValue)
        : m_pAttrDef(pAttrDef), m_outpValue(outpValue), m_bFound(false) {}

    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const uint64_t& value) override {
        if (m_pAttrDef == pAttrDef) {
            m_bFound = true;
            *m_outpValue = value;
        }
        return !m_bFound;
    }

    bool WasFound() const { return m_bFound; }

private:
    const CEconItemAttributeDefinition* m_pAttrDef; // +0x08
    uint64_t* m_outpValue;                          // +0x10
    bool m_bFound;                                  // +0x18
};

inline CEconItem::attribute_t* CEconItem::FindDynamicAttributeInternal(const CEconItemAttributeDefinition* pAttrDef) {
    if (m_pCustomData) {
        for (int i = 0; i < m_pCustomData->m_vecAttributes.Count(); ++i) {
            if (m_pCustomData->m_vecAttributes[i].m_unDefinitionIndex == pAttrDef->GetDefinitionIndex()) {
                return &m_pCustomData->m_vecAttributes[i];
            }
        }
    } else if (m_dirtyBits.m_bHasAttribSingleton) {
        if (m_customAttribSingleton.m_unDefinitionIndex == pAttrDef->GetDefinitionIndex()) {
            return &m_customAttribSingleton;
        }
    }
    return nullptr;
}

inline CEconItem::attribute_t& CEconItem::AddDynamicAttributeInternal() {
    if (GetDynamicAttributeCountInternal() == 0 && m_pCustomData == nullptr) {
        m_dirtyBits.m_bHasAttribSingleton = true;
        return m_customAttribSingleton;
    }
    EnsureCustomDataExists();
    return m_pCustomData->m_vecAttributes[m_pCustomData->m_vecAttributes.AddToTail()];
}

template <typename T>
void CEconItem::SetDynamicAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const T& value) {
    const ISchemaAttributeTypeBase<T>* pAttrType = dynamic_cast<const ISchemaAttributeTypeBase<T>*>(pAttrDef->m_pAttrType);
    if (pAttrType) {
        attribute_t* pEconAttrib = FindDynamicAttributeInternal(pAttrDef);
        if (!pEconAttrib) {
            pEconAttrib = &AddDynamicAttributeInternal();
            pEconAttrib->m_unDefinitionIndex = pAttrDef->GetDefinitionIndex();
            pAttrType->InitializeNewEconAttributeValue(&pEconAttrib->m_value);
        }
        pAttrType->ConvertTypedValueToEconAttributeValue(value, &pEconAttrib->m_value);

        T dbgValue;
        FindAttribute(this, pAttrDef, &dbgValue);

        std::string sBytes;
        std::string sDbgBytes;
        pAttrType->ConvertTypedValueToByteStream(value, &sBytes);
        pAttrType->ConvertTypedValueToByteStream(dbgValue, &sDbgBytes);
    }
}

template <typename T>
void ISchemaAttributeTypeBase<T>::LoadByteStreamToEconAttributeValue(CEconItem* pTargetItem, const CEconItemAttributeDefinition* pAttrDef,
                                                                     const std::string& sBytes) const {
    T typedValue;
    ConvertByteStreamToTypedValue(sBytes, &typedValue);
    pTargetItem->SetDynamicAttributeValue(pAttrDef, typedValue);
}
