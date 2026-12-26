// src: str "No conversion from %s to uint now\n", imp:tier0.dll!V_strtoui64 (client.dll:0x634150);
//      public Source 2 SDK CEntityKeyValues unsigned int getter. guess - function name GetEntityKeyValueUInt.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stdint.h>
#include "source2/entity_common.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) uint64_t V_strtoui64(const char* pString, char** pEnd, int nBase);
extern const char* GetFieldTypeName(uint16_t nType); // src: client.dll:0x08ea60; guess: name
extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue; // src: client.dll:0x1190d60

constexpr fieldtype_t FIELD_STRING_EXT = static_cast<fieldtype_t>(2);
constexpr fieldtype_t FIELD_INT64_EXT = static_cast<fieldtype_t>(26);

static inline int FindEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            return i;
        }
    }
    return -1;
}

static inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

static inline uint32_t StringToUint32(const char* pStr, uint32_t nDefault, char*& pEnd) {
    pEnd = nullptr;
    if (!pStr) {
        return nDefault;
    }
    uint64_t uVal = V_strtoui64(pStr, &pEnd, 10);
    return (uVal < 0xFFFFFFFFULL) ? static_cast<uint32_t>(uVal) : 0xFFFFFFFFu;
}

// client.dll:0x634150 (430 B)
uint32_t GetEntityKeyValueUInt(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, nKeyHash);
    const CVariant* pVar = reinterpret_cast<const CVariant*>(&kv);
    uint32_t nResult = 0;
    char* pEnd1;
    char* pEnd2;
    switch (pVar->m_type) {
    case FIELD_VOID:
        break;
    case FIELD_INT64_EXT: {
        int64_t nVal = pVar->m_nValue64;
        if (nVal > 0xFFFFFFFFLL) {
            nResult = 0xFFFFFFFFu;
        } else {
            nResult = (nVal < 0) ? 0u : static_cast<uint32_t>(nVal);
        }
        break;
    }
    case FIELD_UINT64: {
        uint64_t uVal = pVar->m_u64;
        nResult = (uVal < 0xFFFFFFFFULL) ? static_cast<uint32_t>(uVal) : 0xFFFFFFFFu;
        break;
    }
    case FIELD_BOOLEAN:
        nResult = static_cast<uint32_t>(pVar->m_bValue);
        break;
    case FIELD_INT32:
        if (pVar->m_nValue >= 0) {
            nResult = static_cast<uint32_t>(pVar->m_nValue);
        }
        break;
    case FIELD_UINT32:
        nResult = pVar->m_uValue;
        break;
    case FIELD_CSTRING:
        nResult = StringToUint32(pVar->m_pszString, 0, pEnd1);
        break;
    case FIELD_STRING_EXT:
        nResult = StringToUint32(pVar->m_pszString ? pVar->m_pszString : "", 0, pEnd2);
        break;
    default:
        Warning("No conversion from %s to uint now\n", GetFieldTypeName(static_cast<uint16_t>(pVar->m_type)));
        break;
    }
    return nResult;
}
