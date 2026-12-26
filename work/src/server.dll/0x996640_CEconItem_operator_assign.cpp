// src: public Source SDK 2013 econ_item.cpp (CEconItem::operator=); server.dll:0x996640 / client.dll:0x8e29a0 (489 B). RTTI .?AVCEconItem@@.
#define SOURCE2_NO_GLOBAL_DELETE // the module calls the sized operator delete (server.dll:0xb7f090) out of line
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_custom_data.h"

inline void CEconItemCustomData::FreeAttributeMemory(CEconItem::attribute_t* pAttrib) {
    const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(pAttrib->m_unDefinitionIndex);
    const ISchemaAttributeType* pAttrType = pAttrDef->m_pAttrType;
    pAttrType->UnloadEconAttributeValue(&pAttrib->m_value);
}

// server.dll:0x996640 (489 B)
CEconItem& CEconItem::operator=(const CEconItem& rhs) {
    if (&rhs == this) {
        return *this;
    }

    m_ulID = rhs.m_ulID;
    SetOriginalID(rhs.GetOriginalID());
    m_unAccountID = rhs.m_unAccountID;
    m_unDefIndex = rhs.m_unDefIndex;
    m_unLevel = rhs.m_unLevel;
    m_unQuality = rhs.m_unQuality;
    m_unInventory = rhs.m_unInventory;
    m_unQuantity = rhs.GetQuantity();
    m_unFlags = rhs.m_unFlags;
    m_unOrigin = rhs.m_unOrigin;
    m_unStyle = rhs.m_unStyle;
    m_equipInstanceSingleton = rhs.m_equipInstanceSingleton;

    if (m_dirtyBits.m_bHasAttribSingleton) {
        CEconItemCustomData::FreeAttributeMemory(&m_customAttribSingleton);
    }
    m_dirtyBits = rhs.m_dirtyBits;
    m_dirtyBits.m_bHasAttribSingleton = false;

    if (rhs.m_pCustomData == nullptr) {
        delete m_pCustomData;
        m_pCustomData = nullptr;
    } else {
        EnsureCustomDataExists();
        m_pCustomData->m_vecEquipped = rhs.m_pCustomData->m_vecEquipped;
    }

    CopyAttributesFrom(rhs);
    return *this;
}

// src: CUtlVector<EquippedInstance_t>::InsertMultipleBefore server.dll:0x9d5e60, client.dll:0x92e0e0: called by the assignment above.
