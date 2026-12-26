// src: public Source SDK 2013 econ_item.cpp (CEconItem, CEconItemCustomData); server.dll:0x9961f0..0x998380.
#define SOURCE2_NO_GLOBAL_DELETE // the module calls the sized operator delete (server.dll:0xb7f090) out of line
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_custom_data.h"

inline void CEconItemCustomData::FreeAttributeMemory(CEconItem::attribute_t* pAttrib) {
    const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(pAttrib->m_unDefinitionIndex);
    const ISchemaAttributeType* pAttrType = pAttrDef->m_pAttrType;
    pAttrType->UnloadEconAttributeValue(&pAttrib->m_value);
}

// server.dll:0x9961f0 (245 B)
CEconItem::~CEconItem() {
    if (m_dirtyBits.m_bHasAttribSingleton) {
        CEconItemCustomData::FreeAttributeMemory(&m_customAttribSingleton);
    }
    if (m_pCustomData) {
        delete m_pCustomData;
    }
}

// server.dll:0x9962f0 (439 B)
CEconItemCustomData::~CEconItemCustomData() {
    for (int i = 0; i < m_vecAttributes.Count(); ++i) {
        FreeAttributeMemory(&m_vecAttributes[i]);
    }
    if (m_pInteriorItem) {
        delete m_pInteriorItem;
    }
}

// server.dll:0x9964b0 (386 B)
void CEconItem::CopyAttributesFrom(const CEconItem& source) {
    for (int i = 0; i < source.GetDynamicAttributeCountInternal(); ++i) {
        const attribute_t& attr = source.GetDynamicAttributeInternal(i);
        const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(attr.m_unDefinitionIndex);
        const ISchemaAttributeType* pAttrType = pAttrDef->m_pAttrType;

        std::string sBytes;
        pAttrType->ConvertEconAttributeValueToByteStream(attr.m_value, &sBytes);
        pAttrType->LoadByteStreamToEconAttributeValue(this, pAttrDef, sBytes);
    }
}

// server.dll:0x998150 (550 B)
void CEconItem::EnsureCustomDataExists() {
    if (m_pCustomData == nullptr) {
        m_pCustomData = new CEconItemCustomData;

        if (m_dirtyBits.m_bHasEquipSingleton) {
            m_pCustomData->m_vecEquipped.AddToTail(m_equipInstanceSingleton);
            m_equipInstanceSingleton = EquippedInstance_t();
            m_dirtyBits.m_bHasEquipSingleton = false;
        }
        if (m_dirtyBits.m_bHasAttribSingleton) {
            m_pCustomData->m_vecAttributes.AddToTail(m_customAttribSingleton);
            m_dirtyBits.m_bHasAttribSingleton = false;
        }
    }
}
