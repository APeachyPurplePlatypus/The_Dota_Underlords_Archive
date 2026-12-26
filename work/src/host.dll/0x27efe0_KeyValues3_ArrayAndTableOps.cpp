// src: host.dll:0x27dae0, 0x27ecb0, 0x27efe0, 0x27f060, 0x27f0c0, 0x280700, 0x2822d0, 0x283da0, 0x283fe0 (KeyValues3 array/table ops & CKV3Table ctor, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 array insertion/element access, table ctor, FindOrCreateMember, RemoveMember(int), SetToEmptyTable(int), and CUtlVector<CKV3TreeIterEntry>::AddToTail.

#include "kv3_core_common.h"

CKV3Table::CKV3Table(int nClusterIndex)
    : m_nClusterIndex(nClusterIndex), m_pHashTable(nullptr) {}

KeyValues3* KeyValues3::ArrayInsertElementAfter(int nIndex) {
    ArrayInsertElementsBefore(nIndex + 1, 1);
    return GetArrayElementInline(nIndex + 1);
}

KeyValues3* KeyValues3::ArrayInsertElementBefore(int nIndex) {
    ArrayInsertElementsBefore(nIndex, 1);
    return GetArrayElementInline(nIndex);
}

void KeyValues3::ArrayInsertElementsBefore(int nIndex, int nCount) {
    CKV3Array* pArr = (CKV3Array*)m_nValue;
    pArr->m_vecElements.InsertMultipleBefore(nIndex, nCount);
    for (int i = 0; i < nCount; ++i) {
        CKeyValues3Context* pCtx = nullptr;
        if (!m_bStandalone) {
            CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (m_nClusterIndex + 1));
            if (pCluster) {
                pCtx = pCluster->m_pContext;
            }
        }
        KeyValues3* pElem;
        if (pCtx) {
            uint8_t eDefault = 1;
            pElem = pCtx->AllocValueFromPool(&pCtx->m_pActiveCluster, &pCtx->m_vecClusters, &eDefault);
        } else {
            pElem = new KeyValues3(1);
        }
        pArr->m_vecElements[nIndex + i] = pElem;
    }
}

KeyValues3* KeyValues3::GetArrayElementChecked(int nIndex) {
    return GetArrayElementInline(nIndex);
}

KeyValues3* KeyValues3::FindOrCreateMember(const CKV3MemberName& name) {
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key(nHash, pszName);
    int nIdx = pTable->FindMember(key, &nBucket);
    return GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithStaticKey(pTable, key, nHash, pszName));
}

bool KeyValues3::RemoveMember(int nIndex) {
    CKV3Table* pTable = GetTable();
    if (GetType() == 9 && nIndex >= 0 && nIndex < pTable->m_vecKeyHashes.Count()) {
        pTable->RemoveMemberAt(this, nIndex);
        return true;
    }
    return false;
}

void KeyValues3::SetToEmptyTable(int nReserve) {
    SetTypeEx(9);
    ((CKV3Table*)m_nValue)->ClearAndReserve(this, nReserve);
}

template int CUtlVector<CKV3TreeIterEntry>::AddToTail();
