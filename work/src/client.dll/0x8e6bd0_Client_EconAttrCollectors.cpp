// src: RTTI (.?AVCSteamAccountIDAttributeCollector@@, .?AVCVisibleAttributeDisplayer@@ in client.dll)
//      disasm (client.dll:0x8e6bd0, 0x8f0960)
// Client econ attribute collectors (Steam account ID & visible attribute displayer).

#include "include/client_econ_attr_collectors.h"

bool CClientSteamAccountIDCollector::OnIterateAttributeValue(const CClientEconAttrDefView* pAttrDef,
                                                             uint32_t unAccountID) {
    if (pAttrDef->m_nAttrValueType == 6) {
        m_AccountIDs.AddToTail(unAccountID);
    }
    return true;
}

bool CClientVisibleAttributeDisplayer::OnIterateAttributeValue(const CClientEconAttrDefView* pAttrDef,
                                                               uint32_t unValue) {
    if (!pAttrDef->m_bHidden) {
        ClientVisibleAttrEntry_t entry;
        entry.m_pAttrDef = pAttrDef;
        entry.m_unValue = unValue;
        m_VisibleAttrs.AddToTail(entry);
    }
    return true;
}
