// src: public Source SDK 2013 econ_item_view.cpp CAttributeList::GetAttributeByID; server.dll:0x9c8800 / client.dll:0x933f40 (261 B),
//      called by the seven CEconItemAttributeIterator_EconItemViewWrapper methods (0x9c76e0..0x9c7980).
// CEconItemSchema::GetAttributeDefinition (server.dll:0x296fa0, 116 B, schema slot 23) is inlined into it; public SDK body.
#include "source2/econ_item_attribute.h"

CEconItemAttributeDefinition* CEconItemSchema::GetAttributeDefinition(int iAttribIndex) {
    int iIndex = m_mapAttributes.Find(iAttribIndex);
    if (m_mapAttributes.IsValidIndex(iIndex)) {
        return &m_mapAttributes[iIndex];
    }
    return nullptr;
}

const CEconItemAttribute* CAttributeList::GetAttributeByID(int iID) const {
    for (int i = 0, nCount = m_Attributes.Count(); i < nCount; ++i) {
        const CEconItemAttributeDefinition* pDef = m_Attributes[i].GetStaticData();
        if (pDef->GetDefinitionIndex() == iID) {
            return &m_Attributes[i];
        }
    }
    return nullptr;
}
