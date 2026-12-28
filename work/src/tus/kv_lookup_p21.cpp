// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp; RTTI (.?AVCKeyValuesDumpContextAsDevMsg@@).
// Reconstructed Source 2 Tier1 KeyValues Lookup, Setter & DevMsg Dump Context TU.

#include "source2/kv_lookup_p21.h"

CKeyValuesSymbol::CKeyValuesSymbol(const char* pszName) {
    m_Value = 0xFFFFFFu;
    m_Value = KeyValuesSystem()->GetSymbolForString(pszName, true).m_Value;
}

CKeyValuesLookupOps* CKeyValuesLookupOps::FindKeySafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, bool bCreate) {
    if (!pSelf) {
        return nullptr;
    }
    if (!pszKeyName || !pszKeyName[0]) {
        return pSelf;
    }
    int nUnusedSym;
    return pSelf->FindKeyInternal(pszKeyName, &nUnusedSym, bCreate);
}

int CKeyValuesLookupOps::GetDataTypeSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, false);
    if (pDat) {
        return pDat->m_iDataType;
    }
    return TYPE_NONE;
}

bool CKeyValuesLookupOps::IsEmptySafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, false);
    if (!pDat) {
        return true;
    }
    if (pDat->m_iDataType == TYPE_NONE) {
        return !(pDat->m_bSubKey && pDat->m_pSub != nullptr);
    }
    return false;
}

void CKeyValuesLookupOps::SetIntBySymbol(int nKeySymbol, int nValue) {
    CKeyValuesLookupOps* pDat = FindKeyBySymbolCreate(nKeySymbol);
    if (pDat) {
        KV_CLEAR_VALUE_BODY(pDat);
        pDat->m_iValue = nValue;
        pDat->m_iDataType = TYPE_INT;
    }
}

void CKeyValuesLookupOps::SetFloatSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, float flValue) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, true);
    if (pDat) {
        KV_CLEAR_VALUE_BODY(pDat);
        pDat->m_flValue = flValue;
        pDat->m_iDataType = TYPE_FLOAT;
    }
}

void CKeyValuesLookupOps::SetIntSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, int nValue) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, true);
    if (pDat) {
        KV_CLEAR_VALUE_BODY(pDat);
        pDat->m_iValue = nValue;
        pDat->m_iDataType = TYPE_INT;
    }
}

void CKeyValuesLookupOps::SetPtrSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, void* pValue) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, true);
    if (pDat) {
        KV_CLEAR_VALUE_BODY(pDat);
        pDat->m_pValue = pValue;
        pDat->m_iDataType = TYPE_PTR;
    }
}

void CKeyValuesLookupOps::SetStringSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, const char* pszValue) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, true);
    if (pDat) {
        pDat->SetStringValue(pszValue);
    }
}

void CKeyValuesLookupOps::SetUint64Safe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, uint64_t nValue) {
    CKeyValuesLookupOps* pDat = FindKeySafe(pSelf, pszKeyName, true);
    if (pDat) {
        KV_CLEAR_VALUE_BODY(pDat);
        pDat->m_u64Value = nValue;
        pDat->m_iDataType = TYPE_UINT64;
    }
}

// server.dll:0xbe7990 / client.dll:0xc04a40 (41 B x2)
void KeyValues::RecursiveSaveToFile(CUtlBuffer& buf, int indentLevel, bool bWriteKey, bool bAllowEmptyString) {
    RecursiveSaveToFile(nullptr, nullptr, &buf, indentLevel, bAllowEmptyString, bWriteKey);
}

bool CKeyValuesDumpContextAsDevMsg::KvEndKey(CKeyValuesTier1* pVal, int nIndentLevel) {
    if (pVal) {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        if (!KvWriteText("}\n")) {
            return false;
        }
    }
    return true;
}

#define KV_DEVMSG_STACKALLOC_ALIGN16(nBytes) \
    ((char*)((((uintptr_t)_alloca(static_cast<size_t>(static_cast<int32_t>(static_cast<uint32_t>(nBytes) + 31u)) & ~static_cast<size_t>(15))) + 16u) & ~static_cast<uintptr_t>(15u)))

bool CKeyValuesDumpContextAsDevMsg::KvWriteIndent(int nIndentLevel) {
    int32_t nSpaces = 2 * nIndentLevel;
    char* pBuf = KV_DEVMSG_STACKALLOC_ALIGN16(nSpaces + 1);
    memset(pBuf, ' ', static_cast<size_t>(nSpaces));
    pBuf[nSpaces] = '\0';
    return KvWriteText(pBuf);
}

bool CKeyValuesDumpContextAsDevMsg::KvWriteText(const char* pszText) {
    if (m_nDevLevel > 0) {
        DevMsg(m_nDevLevel, "%s", pszText);
    } else {
        Msg("%s", pszText);
    }
    return true;
}
