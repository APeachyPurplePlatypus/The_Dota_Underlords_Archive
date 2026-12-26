// src: RTTI (.?AVCKeyValuesDumpContextToLoggingChannel@@ in server.dll);
// Reconstructed Source 2 server KeyValues dump context KvWriteIndent & KvWriteValue TU.

#include "source2/kv_dump_text_p20.h"

#define KV_STACKALLOC_ALIGN16(nBytes) \
    ((char*)((((uintptr_t)_alloca(static_cast<size_t>(static_cast<int32_t>(static_cast<uint32_t>(nBytes) + 31u)) & ~static_cast<size_t>(15))) + 16u) & ~static_cast<uintptr_t>(15u)))

// 1. CKeyValuesDumpContextToLoggingChannel::KvWriteIndent (server.dll:0xbe2010, 1ch, 137 B)
bool CKeyValuesDumpContextTextFormatter::KvWriteIndent(int32_t nIndentLevel) {
    int32_t nLength = 2 * nIndentLevel;
    char* pszIndent = KV_STACKALLOC_ALIGN16(nLength + 1);
    memset(pszIndent, ' ', static_cast<size_t>(nLength));
    pszIndent[nLength] = '\0';
    return KvWriteText(pszIndent);
}

// 2. CKeyValuesDumpContextToLoggingChannel::KvWriteValue (server.dll:0xbe20c0, 1ch, 740 B)
bool CKeyValuesDumpContextTextFormatter::KvWriteValue(CKVLogDumpValueNode* pVal, int32_t nIndentLevel) {
    if (!pVal) {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        if (!KvWriteText("<< NULL >>\n")) {
            return false;
        }
        return true;
    }

    if (!KvWriteIndent(nIndentLevel)) {
        return false;
    }
    const char* pszKeyName = KeyValuesSystem()->GetStringForSymbol(static_cast<int32_t>(pVal->m_iKeyName & 0xFFFFFFu));
    if (!KvWriteText(pszKeyName)) {
        return false;
    }
    if (!KvWriteText(" ")) {
        return false;
    }

    uint32_t nKeyFlags = pVal->m_iKeyName;
    int32_t eType = static_cast<int32_t>((nKeyFlags >> 24) & 7u);
    switch (eType) {
    case 1: { // TYPE_STRING
        const char* pszVal = (nKeyFlags & (1u << 28))
            ? *static_cast<const char* const*>(static_cast<const void*>(pVal))
            : static_cast<const char*>(static_cast<const void*>(pVal));
        if (!KvWriteText(pszVal)) {
            return false;
        }
        break;
    }
    case 2: { // TYPE_INT
        int32_t nVal = pVal->GetInt(nullptr, 0);
        char* pBuf = KV_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "int( %d = 0x%X )", nVal, nVal);
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case 3: { // TYPE_FLOAT
        float flVal = pVal->GetFloat(nullptr, 0.0f);
        char* pBuf = KV_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "float( %f )", static_cast<double>(flVal));
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case 4: { // TYPE_PTR
        char* pBuf = KV_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "ptr( 0x%p )", pVal->m_Opaque00);
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case 5: { // TYPE_WSTRING
        const wchar_t* pwsz = pVal->GetWString(L"", nullptr, nullptr);
        int32_t nLen = static_cast<int32_t>(wcslen(pwsz));
        int32_t nAlloc = nLen * 2 + 64;
        char* pBuf = static_cast<char*>(g_pMemAlloc->Alloc(static_cast<size_t>(nAlloc)));
        V_snprintf(pBuf, nAlloc, "%ls [wstring, len = %d]", pwsz, nLen);
        bool bOk = KvWriteText(pBuf);
        g_pMemAlloc->Free(pBuf);
        if (!bOk) {
            return false;
        }
        break;
    }
    case 7: { // TYPE_UINT64
        const uint64_t* pU64 = (nKeyFlags & (1u << 28))
            ? *static_cast<const uint64_t* const*>(static_cast<const void*>(pVal))
            : &pVal->m_Opaque00;
        uint64_t uVal = *pU64;
        char* pBuf = KV_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "u64( %lld = 0x%llX )", uVal, uVal);
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    default:
        break;
    }

    return KvWriteText("\n");
}
