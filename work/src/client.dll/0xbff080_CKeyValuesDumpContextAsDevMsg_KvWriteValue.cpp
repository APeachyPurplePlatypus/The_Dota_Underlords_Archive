// src: RTTI (.?AVCKeyValuesDumpContextAsDevMsg@@ in client.dll:0xe448c0, vtable slot 1)
//      str "int( %d = 0x%X )", "float( %f )", "ptr( 0x%p )", "%ls [wstring, len = %d]", "u64( %lld = 0x%llX )", " ", "\n", "<< NULL >>\n"
//      imp:tier0.dll!KeyValuesSystem, imp:tier0.dll!V_snprintf, imp:tier0.dll!g_pMemAlloc
// client.dll:0xbff080 CKeyValuesDumpContextAsDevMsg::KvWriteValue (740 B), twin of server.dll:0xbe20c0.
#define SOURCE2_NO_GLOBAL_NEW
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

// Value getters of a KeyValues node (not yet attributed to a named method).
struct CKeyValuesValueReader : public CKeyValuesTier1 {
    int32_t FUN_bfd8d0(const char* pszKey, int32_t nDefault);                                 // src: client.dll:0xbfd8d0
    float FUN_bfd790(const char* pszKey, float flDefault);                                    // src: client.dll:0xbfd790
    const wchar_t* FUN_bfe2c0(const wchar_t* pwszDefault, const char* pszKey, void* pUnused); // src: client.dll:0xbfe2c0
};

class CKeyValuesDumpContextAsDevMsg {
public:
    virtual bool KvBeginKey(CKeyValuesTier1* pVal, int nIndentLevel);
    virtual bool KvWriteValue(CKeyValuesTier1* pVal, int nIndentLevel);
    virtual bool KvEndKey(CKeyValuesTier1* pVal, int nIndentLevel);
    virtual bool KvWriteIndent(int nIndentLevel);
    virtual bool KvWriteText(const char* pszText);
    int m_nDevLevel;
};

#define KV_DEVMSG_STACKALLOC_ALIGN16(nBytes) \
    ((char*)((((uintptr_t)_alloca(static_cast<size_t>(static_cast<int32_t>(static_cast<uint32_t>(nBytes) + 31u)) & ~static_cast<size_t>(15))) + 16u) & ~static_cast<uintptr_t>(15u)))

bool CKeyValuesDumpContextAsDevMsg::KvWriteValue(CKeyValuesTier1* pKey, int nIndentLevel) {
    CKeyValuesValueReader* pVal = static_cast<CKeyValuesValueReader*>(pKey);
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
    const char* pszKeyName = KeyValuesSystem()->GetStringForSymbol(pVal->m_iKeyName);
    if (!KvWriteText(pszKeyName)) {
        return false;
    }
    if (!KvWriteText(" ")) {
        return false;
    }

    int32_t eType = static_cast<int32_t>(pVal->m_iDataType);
    switch (eType) {
    case CKeyValuesTier1::TYPE_STRING: {
        const char* pszVal = pVal->m_bAllocatedExternal ? pVal->m_sValue : pVal->m_szInline;
        if (!KvWriteText(pszVal)) {
            return false;
        }
        break;
    }
    case CKeyValuesTier1::TYPE_INT: {
        int32_t nVal = pVal->FUN_bfd8d0(nullptr, 0);
        char* pBuf = KV_DEVMSG_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "int( %d = 0x%X )", nVal, nVal);
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case CKeyValuesTier1::TYPE_FLOAT: {
        float flVal = pVal->FUN_bfd790(nullptr, 0.0f);
        char* pBuf = KV_DEVMSG_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "float( %f )", static_cast<double>(flVal));
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case CKeyValuesTier1::TYPE_PTR: {
        char* pBuf = KV_DEVMSG_STACKALLOC_ALIGN16(128);
        V_snprintf(pBuf, 128, "ptr( 0x%p )", pVal->m_pValue);
        if (!KvWriteText(pBuf)) {
            return false;
        }
        break;
    }
    case CKeyValuesTier1::TYPE_WSTRING: {
        const wchar_t* pwsz = pVal->FUN_bfe2c0(L"", nullptr, nullptr);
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
    case CKeyValuesTier1::TYPE_UINT64: {
        const uint64_t* pU64 = pVal->m_bAllocatedExternal ? pVal->m_pu64Value : &pVal->m_u64Value;
        uint64_t uVal = *pU64;
        char* pBuf = KV_DEVMSG_STACKALLOC_ALIGN16(128);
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
