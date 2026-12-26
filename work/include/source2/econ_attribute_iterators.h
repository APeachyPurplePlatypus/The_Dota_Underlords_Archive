#pragma once
// src: RTTI .?AVCEconItemAttributeIterator_ApplyAttributeFloat@@ (vtable server.dll:0xf9ae08); public TF2 SDK
//      game/shared/econ/attribute_manager.cpp (class and member names). The constructor is expanded in server.dll:0x994970, which
//      stores the outer entity, the value, the hook and the list.
#include "econ_item.h"
#include "econ_item_attribute.h"
#include "server_entities.h"

// public TF2 SDK econ_item_schema.h; the numbers without a name here follow the jump tables server.dll:0x9947d0 and 0x99490c
enum EAttributeDescriptionFormat {
    ATTDESCFORM_VALUE_IS_PERCENTAGE = 0,
    ATTDESCFORM_VALUE_IS_INVERTED_PERCENTAGE = 1,
    ATTDESCFORM_VALUE_IS_ADDITIVE = 2,
    ATTDESCFORM_VALUE_IS_ADDITIVE_PERCENTAGE = 3,
    ATTDESCFORM_VALUE_IS_OR = 4,
    ATTDESCFORM_ADDITIVE_7 = 7,  // guess: name
    ATTDESCFORM_ADDITIVE_9 = 9,  // guess: name
    ATTDESCFORM_REPLACE_12 = 12, // guess: name
};

// public TF2 SDK CEconItemAttributeDefinition::GetCachedClass
inline CUtlSymbolLarge GetCachedClass(const CEconItemAttributeDefinition* pAttrDef) {
    CEconItemAttributeDefinition* pDef = const_cast<CEconItemAttributeDefinition*>(pAttrDef);
    if (!pDef->m_iszAttributeClass.m_pString && pDef->m_sAttributeClass.m_pString) {
        CUtlSymbolLarge iszPooledClass = g_pEntitySystem->AllocPooledString(pDef->m_sAttributeClass.m_pString);
        pDef->m_iszAttributeClass = iszPooledClass;
    }
    return pDef->m_iszAttributeClass;
}

// public TF2 SDK attribute_manager.cpp
inline void ApplyAttribute(const CEconItemAttributeDefinition* pAttrDef, float& flValue, const float flValueModifier) {
    switch (static_cast<EAttributeDescriptionFormat>(pAttrDef->m_iDescriptionFormat)) {
    case ATTDESCFORM_VALUE_IS_PERCENTAGE:
    case ATTDESCFORM_VALUE_IS_INVERTED_PERCENTAGE:
        flValue *= flValueModifier;
        break;
    case ATTDESCFORM_VALUE_IS_ADDITIVE:
    case ATTDESCFORM_VALUE_IS_ADDITIVE_PERCENTAGE:
    case ATTDESCFORM_ADDITIVE_7:
    case ATTDESCFORM_ADDITIVE_9:
        flValue += flValueModifier;
        break;
    case ATTDESCFORM_REPLACE_12:
        flValue = flValueModifier;
        break;
    case ATTDESCFORM_VALUE_IS_OR:
        flValue = static_cast<int>(flValue) | static_cast<int>(flValueModifier);
        break;
    default:
        break;
    }
}

class CEconItemAttributeIterator_ApplyAttributeFloat : public IEconItemAttributeIterator {
public:
    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int value) override;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, float value) override;

    CBaseEntity* m_pOuter;                // +0x08
    float m_flValue;                      // +0x10
    CUtlSymbolLarge m_iszAttribHook;      // +0x18
    CUtlVector<CBaseEntity*>* m_pItemList; // +0x20
};
static_assert(sizeof(CEconItemAttributeIterator_ApplyAttributeFloat) == 0x28, "CEconItemAttributeIterator_ApplyAttributeFloat size");
