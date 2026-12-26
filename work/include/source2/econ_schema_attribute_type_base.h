#pragma once
// rf1 2026-11-29.
// src: public Source SDK 2013 game/shared/econ/econ_item.h: Internal_GetAttributeTypeUniqueIdentifierNextValue (body in
//      econ_item_schema.cpp), GetAttributeTypeUniqueIdentifier<T>, ISchemaAttributeTypeBase<T>::GetTypeUniqueIdentifier.
//      RTTI .?AV?$ISchemaAttributeTypeBase@VVector@@@@ (and 6 more) : ISchemaAttributeType; slot 1 server.dll 0x9c8ca0.
// This build: the next-value function is expanded inline in every instantiation (counter server.dll 0x12bd64c), so it
// is declared inline here with the SDK body.
#include "econ_item_attributes.h"

inline unsigned int Internal_GetAttributeTypeUniqueIdentifierNextValue() {
    static unsigned int s_unUniqueCounter = 0;

    unsigned int unCounter = s_unUniqueCounter;
    s_unUniqueCounter++;
    return unCounter;
}

template <typename T>
unsigned int GetAttributeTypeUniqueIdentifier() {
    static unsigned int s_unUniqueCounter = Internal_GetAttributeTypeUniqueIdentifierNextValue();
    return s_unUniqueCounter;
}

template <typename TAttribInMemoryType>
class ISchemaAttributeTypeBase : public ISchemaAttributeType {
public:
    // Returns a unique identifier per run based on the type of <TAttribInMemoryType>.
    unsigned int GetTypeUniqueIdentifier() const override {
        return GetAttributeTypeUniqueIdentifier<TAttribInMemoryType>();
    }

    // server.dll:0x9ce140, 0x9ce1b0, 0x9ce210; body in econ_item_dynamic_attribute.h (needs the complete value type)
    void LoadByteStreamToEconAttributeValue(CEconItem* pTargetItem, const CEconItemAttributeDefinition* pAttrDef,
                                            const std::string& sBytes) const override;

    // public SDK: values that fit are stored in place, larger ones behind the pointer
    void ConvertTypedValueToEconAttributeValue(const TAttribInMemoryType& typedValue, attribute_data_union_t* out_pValue) const {
        if (sizeof(TAttribInMemoryType) <= sizeof(uint32_t)) {
            *reinterpret_cast<TAttribInMemoryType*>(&out_pValue->asUint32) = typedValue;
        } else if (sizeof(TAttribInMemoryType) <= sizeof(uintptr_t)) {
            *reinterpret_cast<TAttribInMemoryType*>(&out_pValue->asBlobPointer) = typedValue;
        } else {
            *reinterpret_cast<TAttribInMemoryType*>(out_pValue->asBlobPointer) = typedValue;
        }
    }

    virtual void ConvertTypedValueToByteStream(const TAttribInMemoryType& typedValue, std::string* out_psBytes) const = 0;  // slot 11
    virtual void ConvertByteStreamToTypedValue(const std::string& sBytes, TAttribInMemoryType* out_pTypedValue) const = 0; // slot 12
};
