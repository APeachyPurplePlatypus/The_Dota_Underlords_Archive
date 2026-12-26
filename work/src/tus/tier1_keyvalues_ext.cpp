// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29fce0..0x29fdf4 (KeyValues::RemoveEverything, 276B x3, 3 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: CKeyValuesOps::RemoveEverything.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_keyvalues_ops.h"

void CKeyValuesOps::RemoveEverything() { // src: host.dll:0x29fce0 (276B x3, 3 chunks)
    CKeyValuesOps* pSub = (m_iDataType == TYPE_NONE && m_bSubKey) ? m_pSub : nullptr;
    while (pSub) {
        CKeyValuesOps* pNext = pSub->m_pPeer;
        pSub->m_pPeer = nullptr;
        pSub->DeleteInternal(1);
        pSub = pNext;
    }
    m_bSubKey = 0;

    CKeyValuesOps* pPeer = m_pPeer;
    while (pPeer && pPeer != this) {
        CKeyValuesOps* pNext = pPeer->m_pPeer;
        pPeer->m_pPeer = nullptr;
        pPeer->DeleteInternal(1);
        pPeer = pNext;
    }

    switch (m_iDataType) {
    case TYPE_STRING:
        if (m_sValue) {
            if (m_bAllocatedExternal) {
                KeyValuesSystem()->FreeKeyValuesString(m_sValue);
            }
            m_sValue = nullptr;
        }
        break;
    case TYPE_WSTRING:
        if (m_wsValue) {
            if (m_bAllocatedExternal) {
                KeyValuesSystem()->FreeKeyValuesWString(m_wsValue);
            }
            m_wsValue = nullptr;
        }
        break;
    case TYPE_UINT64:
        if (m_bAllocatedExternal) {
            delete m_pu64Value;
        }
        break;
    default:
        break;
    }
    m_iDataType = TYPE_NONE;
    m_bAllocatedExternal = 0;
    m_bSubKey = 0;
}
