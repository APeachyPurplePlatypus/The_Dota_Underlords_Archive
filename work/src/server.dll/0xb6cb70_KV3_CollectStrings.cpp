// src: guess - recursively collects all string values and member names from a KeyValues3 tree into a string pool
//      (server.dll:0xb6cb70, 338 B, 4-chunk; kv3lib binary serializer string table pass).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/tier1/kv3.h"

const char* KV3_GetMemberName(const KeyValues3* pKV, int nIndex); // src: server.dll:0xb5e8f0
const char** KV3StringPool_AddString(CKV3StringPool* pPool, const char** pOut, const char* pszStr, int nLen); // src: server.dll:0x76bab0

static inline void KV3StringPool_AddCString(CKV3StringPool* pPool, const char* pszStr) {
    const char* pOut;
    int nLen = pszStr ? static_cast<int>(strlen(pszStr)) : 0;
    KV3StringPool_AddString(pPool, &pOut, pszStr, nLen);
}

bool KV3_CollectStrings(CKV3StringPool* pPool, KeyValues3* pKV) {
    switch (pKV->GetType()) {
    case 6: {
        const char* pszStr = pKV->GetString("");
        KV3StringPool_AddCString(pPool, pszStr);
        return true;
    }
    case 8: {
        int nCount = pKV->GetArrayElementCount();
        for (int i = 0; i < nCount; ++i) {
            if (!KV3_CollectStrings(pPool, pKV->GetArrayElementChecked(i))) {
                return false;
            }
        }
        break;
    }
    case 9: {
        int nCount = pKV->GetMemberCount();
        for (int i = 0; i < nCount; ++i) {
            const char* pszName = KV3_GetMemberName(pKV, i);
            KV3StringPool_AddCString(pPool, pszName);
            if (!KV3_CollectStrings(pPool, pKV->GetMemberByIndex(i))) {
                return false;
            }
        }
        break;
    }
    default:
        break;
    }
    return true;
}
