// src: host.dll:0x27e460 (CKV3Table::AddMember, 1216 B, 3-DLL shared)
//      host.dll:0x27f700 (CKV3Table::CopyFrom, 1084 B 5-chunk, 3-DLL shared)
//      host.dll:0x2823c0 (KeyValues3::Free, 999 B 6-chunk, 3-DLL shared)
// Source 2 Tier1 kv3lib table member insertion, deep copy, and value cleanup.

#include "source2/tier1/kv3.h"
#include "source2/tier1/kv3_context.h"

KeyValues3::KeyValues3(uint8_t nTypeEx) {
    m_bStandalone = 1;
    m_nTypeEx = nTypeEx;
    m_nFlags = 0;
    m_nValue = 0;
    InitType();
}

inline const char* CKV3Table::AllocKeyName(KeyValues3* pParent, const char* pszSrc) {
    CKeyValues3Context* pCtx = nullptr;
    if (!pParent->m_bStandalone) {
        CKV3ValueClusterInline* pCluster = reinterpret_cast<CKV3ValueClusterInline*>(
            pParent - (pParent->m_nClusterIndex + 1));
        if (pCluster) {
            pCtx = reinterpret_cast<CKeyValues3Context*>(pCluster->m_pNextFree);
        }
    }
    if (pCtx) {
        int nLen = pszSrc ? static_cast<int>(strlen(pszSrc)) : 0;
        const char* pszPooled;
        pCtx->m_StringPool.FindOrAddString(&pszPooled, pszSrc, nLen);
        return pszPooled ? pszPooled : "";
    }
    if (!pszSrc) {
        return nullptr;
    }
    size_t nBytes = static_cast<size_t>(static_cast<int>(strlen(pszSrc))) + 1;
    char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nBytes));
    strcpy(pCopy, pszSrc);
    return pCopy;
}

void CKV3Table::CopyFrom(KeyValues3* pParent, const CKV3Table* pSrc) {
    int nCount = pSrc->m_vecKeyHashes.Count();
    ClearAndReserve(pParent, nCount);
    m_vecKeyHashes.SetCountNonDestructively(nCount);
    m_vecValues.SetCountNonDestructively(nCount);
    m_vecKeyNames.SetCountNonDestructively(nCount);
    m_vecKeyTypes.SetCountNonDestructively(nCount);

    for (int i = 0; i < nCount; ++i) {
        const char* pszSrc = pSrc->m_vecKeyNames[i];
        m_vecKeyHashes[i] = pSrc->m_vecKeyHashes[i];
        m_vecKeyTypes[i] = 0;
        const char* pszKey = AllocKeyName(pParent, pszSrc);
        m_vecKeyNames[i] = pszKey;

        KeyValues3* pVal;
        CKeyValues3Context* pCtx2 = nullptr;
        if (!pParent->m_bStandalone) {
            CKV3ValueClusterInline* pCluster = reinterpret_cast<CKV3ValueClusterInline*>(
                pParent - (pParent->m_nClusterIndex + 1));
            if (pCluster) {
                pCtx2 = reinterpret_cast<CKeyValues3Context*>(pCluster->m_pNextFree);
            }
        }
        if (pCtx2) {
            uint8_t eDefault = 1;
            pVal = pCtx2->AllocValueFromPool(
                &pCtx2->m_pActiveCluster, &pCtx2->m_vecClusters, &eDefault);
        } else {
            pVal = new KeyValues3(1);
        }
        m_vecValues[i] = pVal;
        m_vecValues[i]->CopyFrom(pSrc->m_vecValues[i]);
    }

    if (nCount >= 128) {
        RebuildHashTable();
    }
}

CKeyValues3Context* KeyValues3::GetContext() {
    if (!m_bStandalone) {
        CKV3ValueClusterInline* pCluster = reinterpret_cast<CKV3ValueClusterInline*>(
            this - (m_nClusterIndex + 1));
        if (pCluster) {
            return reinterpret_cast<CKeyValues3Context*>(pCluster->m_pNextFree);
        }
    }
    return nullptr;
}

static inline char* KV3_StrDup(const char* pName) {
    if (!pName) {
        return nullptr;
    }
    int nLength = static_cast<int>(strlen(pName));
    size_t nAllocationSize = static_cast<size_t>(nLength) + 1;
    char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nAllocationSize));
    strcpy(pCopy, pName);
    return pCopy;
}

int CKV3Table::AddMember(KeyValues3* pParent, const CKV3MemberName& name, bool bStaticString) {
    if (m_vecKeyHashes.Count() >= 128 && !m_pHashTable) {
        RebuildHashTable();
    }

    uint8_t nKeyFlags = 0;
    int nIndex = m_vecKeyHashes.AppendToTail(reinterpret_cast<const CKV3MemberNameHash&>(name.m_nHash));

    if (bStaticString) {
        m_vecKeyNames.AppendToTail(name.m_pszName);
        nKeyFlags = 1;
    } else {
        const char* pszSrc = name.m_pszName;
        CKeyValues3Context* pCtx = pParent->GetContext();
        const char* pszKeyName;
        if (pCtx) {
            int nLen = pszSrc ? static_cast<int>(strlen(pszSrc)) : 0;
            const char* pszPooled;
            pCtx->m_StringPool.FindOrAddString(&pszPooled, pszSrc, nLen);
            pszKeyName = pszPooled ? pszPooled : "";
        } else {
            pszKeyName = KV3_StrDup(pszSrc);
        }
        m_vecKeyNames.AppendToTail(pszKeyName);
    }

    CKeyValues3Context* pCtx = pParent->GetContext();
    KeyValues3* pVal;
    if (pCtx) {
        uint8_t eDefault = 1;
        pVal = pCtx->AllocValueFromPool(
            &pCtx->m_pActiveCluster, &pCtx->m_vecClusters, &eDefault);
    } else {
        pVal = new KeyValues3(1);
    }
    m_vecValues.AppendToTail(pVal);
    m_vecKeyTypes.AppendToTail(nKeyFlags);

    if (m_pHashTable) {
        m_pHashTable->DoInsert(name.m_nHash, nIndex, name.m_nHash, nullptr);
    }
    return nIndex;
}

void KeyValues3::Free(int nMode) {
    switch (GetTypeEx()) {
    case 0x06:
        g_pMemAlloc->Free(reinterpret_cast<void*>(m_nValue));
        m_nValue = 0;
        break;
    case 0x08: {
        CKV3Array* pArr = reinterpret_cast<CKV3Array*>(m_nValue);
        if (nMode == 0) {
            for (KeyValues3* pElem : pArr->m_vecElems) {
                DeleteValue(pElem);
            }
        }
        CKeyValues3Context* pCtx = GetContext();
        if (pCtx) {
            if (nMode != 1) {
                pCtx->FreeClusterElement(
                    pArr,
                    static_cast<CKV3ArrayCluster*>(nullptr),
                    &pCtx->m_vecArrayClusters,
                    &pCtx->m_pActiveArrayCluster);
            }
        } else {
            delete pArr;
        }
        m_nValue = 0;
        break;
    }
    case 0x07:
    case 0x37:
        if (m_nValue) {
            g_pMemAlloc->Free(reinterpret_cast<void*>(m_nValue));
        }
        m_nValue = 0;
        break;
    case 0x09: {
        CKV3Table* pTbl = reinterpret_cast<CKV3Table*>(m_nValue);
        if (pTbl) {
            int nCount = pTbl->m_vecValues.Count();
            if (nMode == 0) {
                for (int i = 0; i < nCount; ++i) {
                    DeleteValue(pTbl->m_vecValues[i]);
                }
            }
            for (int i = 0; i < nCount; ++i) {
                const char* psz = pTbl->m_vecKeyNames[i];
                if (!GetContext() && psz) {
                    g_pMemAlloc->Free(const_cast<char*>(psz));
                }
            }
            delete pTbl->m_pHashTable;
            pTbl->m_pHashTable = nullptr;
            CKeyValues3Context* pCtx = GetContext();
            if (pCtx) {
                if (nMode != 1) {
                    pCtx->FreeClusterElement(
                        pTbl,
                        static_cast<CKV3TableCluster*>(nullptr),
                        &pCtx->m_vecTableClusters,
                        &pCtx->m_pActiveTableCluster);
                }
            } else {
                delete pTbl;
            }
        }
        m_nValue = 0;
        break;
    }
    case 0x48:
    case 0x58:
        if (m_bHasMeta) {
            operator delete[](reinterpret_cast<void*>(m_nValue));
        }
        m_nValue = 0;
        m_bHasMeta = 0;
        m_nArraySubType = 0;
        break;
    default:
        break;
    }
}
