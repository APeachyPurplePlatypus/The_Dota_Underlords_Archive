// src: str "No conversion from %s to int now\n" (client.dll:0x0884b0, 458 B); the case values are the schema fieldtype ids
#include <stdint.h>
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern const char* GetFieldTypeName(int16_t nType); // src: client.dll:0x08ea60; guess: name

constexpr fieldtype_t FIELD_INT64 = static_cast<fieldtype_t>(26); // public Source 2 SDK datamap.h

// src: guess - converts any numeric or text variant to int32 with clamping for 64-bit/unsigned integers
bool VariantToInt(const CVariant* pValue, int32_t* pnResult) {
    switch (pValue->m_type) {
    case FIELD_VOID:
        *pnResult = 0;
        return false;
    case FIELD_INT64: {
        int64_t val = pValue->m_nValue64;
        int64_t clamped = (val > INT32_MAX) ? static_cast<int64_t>(INT32_MAX)
                        : ((val < INT32_MIN) ? static_cast<int64_t>(INT32_MIN) : val);
        *pnResult = static_cast<int32_t>(clamped);
        return true;
    }
    case FIELD_UINT64:
        *pnResult = static_cast<int32_t>(
            (pValue->m_u64 < static_cast<uint64_t>(INT32_MAX))
                ? pValue->m_u64
                : static_cast<uint64_t>(INT32_MAX));
        return true;
    case FIELD_INT32:
        *pnResult = pValue->m_nValue;
        return true;
    case FIELD_UINT32:
        *pnResult = (pValue->m_uValue < static_cast<uint32_t>(INT32_MAX))
            ? static_cast<int32_t>(pValue->m_uValue)
            : INT32_MAX;
        return true;
    case FIELD_FLOAT32:
        *pnResult = static_cast<int32_t>(pValue->m_flValue);
        return true;
    case FIELD_FLOAT64:
        *pnResult = static_cast<int32_t>(pValue->m_dValue);
        return true;
    case FIELD_BOOLEAN:
        *pnResult = pValue->m_bValue;
        return true;
    case FIELD_CSTRING:
        *pnResult = pValue->m_pszString ? V_atoi(pValue->m_pszString) : 0;
        return pValue->m_pszString != nullptr;
    case FIELD_STRING:
        *pnResult = V_atoi(pValue->m_pszString ? pValue->m_pszString : "");
        return pValue->m_pszString != nullptr;
    default:
        Warning("No conversion from %s to int now\n", GetFieldTypeName(pValue->m_type));
        return false;
    }
}
