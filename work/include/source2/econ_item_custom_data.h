#pragma once
// src: public Source SDK 2013 econ_item.h CEconItemCustomData; layout from its constructor (inlined in server.dll:0x998150) and
//      destructor (server.dll:0x9962f0). In a header of its own so that econ_item.h does not need CUtlVector.
#include "econ_item.h"
#include "tier1/utlvector.h"

class CEconItemCustomData {
public:
    CEconItemCustomData() : m_pInteriorItem(nullptr), m_vecAttributes(1, 0), m_vecEquipped(1, 0) {}
    ~CEconItemCustomData(); // server.dll:0x9962f0 / client.dll:0x8e2650

    static void FreeAttributeMemory(CEconItem::attribute_t* pAttrib);

    CEconItem* m_pInteriorItem;                         // +0x00
    CUtlVector<CEconItem::attribute_t> m_vecAttributes; // +0x08
    CUtlVector<EquippedInstance_t> m_vecEquipped;       // +0x20
};
static_assert(sizeof(CEconItemCustomData) == 0x38, "CEconItemCustomData size");

inline int CEconItem::GetDynamicAttributeCountInternal() const {
    return m_pCustomData ? m_pCustomData->m_vecAttributes.Count() : (m_dirtyBits.m_bHasAttribSingleton ? 1 : 0);
}

inline const CEconItem::attribute_t& CEconItem::GetDynamicAttributeInternal(int iAttrIndex) const {
    return m_pCustomData ? m_pCustomData->m_vecAttributes[iAttrIndex] : m_customAttribSingleton;
}
