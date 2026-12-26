// src: guess - KV3_FormatMemberName (server.dll:0xb5e920, client.dll:0xaab1a0)
#include "source2/tier0/bufferstring.h"
#include "source2/tier1/kv3.h"

bool IsValidKV3Identifier(const char* pszStr, bool bAllowEmpty);
bool QuoteAndEscapeString(const char* pszStr, CBufferString* pOut);

static inline const char* GetMemberNameByIndex(const KeyValues3* pKV, int nIndex) {
    if (pKV->GetType() != 9)
        return nullptr;
    const CKV3Table* pTable = pKV->GetTable();
    if (nIndex < 0 || nIndex >= pTable->m_vecKeyHashes.Count())
        return nullptr;
    return pTable->m_vecKeyNames[nIndex];
}

void KV3_FormatMemberName(const KeyValues3* pKV, int nIndex, CBufferString* pOut) {
    const char* pszName = GetMemberNameByIndex(pKV, nIndex);
    if (IsValidKV3Identifier(pszName, false)) {
        pOut->Set(pszName);
    } else {
        QuoteAndEscapeString(pszName, pOut);
    }
}
