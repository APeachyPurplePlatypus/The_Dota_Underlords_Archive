// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29fe00..0x2a0045, server.dll:0xbe7ae0, client.dll:0xc04b90
//      (KeyValues::RemoveSubKey, 581B x3, 3 chunks x3 = 9 rows);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: CKeyValuesOps::RemoveSubKey.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_keyvalues_ops.h"

void CKeyValuesOps::RemoveSubKey(CKeyValuesOps* pSubKey, bool bDelete) { // src: host.dll:0x29fe00 (581B x3, 3 chunks)
    if (!pSubKey) {
        return;
    }

    CKeyValuesOps* pFirst = (m_iDataType == TYPE_NONE && m_bSubKey) ? m_pSub : nullptr;
    if (pFirst == pSubKey) {
        CKeyValuesOps* pNext = pSubKey->m_pPeer;
        if (!pNext) {
            m_bSubKey = 0;
        } else {
            if (m_iDataType != TYPE_NONE) {
                KV_CLEAR_VALUE_NOZERO_BODY(this);
                m_iDataType = TYPE_NONE;
                m_bAllocatedExternal = 0;
                m_bSubKey = 0;
            }
            m_pSub = pNext;
            m_bSubKey = 1;
        }
    } else {
        CKeyValuesOps* pCur = (m_iDataType == TYPE_NONE && m_bSubKey) ? m_pSub : nullptr;
        while (pCur) {
            if (!pCur->m_pPeer) {
                break;
            }
            if (pCur->m_pPeer == pSubKey) {
                pCur->m_pPeer = pSubKey->m_pPeer;
                break;
            }
            pCur = pCur->m_pPeer;
        }
    }

    pSubKey->m_pPeer = nullptr;

    if (bDelete) {
        CKeyValuesOps* pSub = (pSubKey->m_iDataType == TYPE_NONE && pSubKey->m_bSubKey) ? pSubKey->m_pSub : nullptr;
        while (pSub) {
            CKeyValuesOps* pNext = pSub->m_pPeer;
            pSub->m_pPeer = nullptr;
            pSub->DeleteInternal(1);
            pSub = pNext;
        }
        pSubKey->m_bSubKey = 0;

        CKeyValuesOps* pPeer = pSubKey->m_pPeer;
        while (pPeer && pPeer != pSubKey) {
            CKeyValuesOps* pNext = pPeer->m_pPeer;
            pPeer->m_pPeer = nullptr;
            pPeer->DeleteInternal(1);
            pPeer = pNext;
        }

        KV_CLEAR_VALUE_BODY(pSubKey);
        KeyValuesSystem()->FreeKeyValuesMemory(pSubKey);
    }
}
