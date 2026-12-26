// src: str "No conversion from %s to float now\n" (server.dll:0x3c2130, 530 B); the case values are the schema fieldtype ids
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) double V_atof(const char* pStr);
extern const char* GetFieldTypeName(int16_t nType); // src: server.dll:0xa3420; guess: name

constexpr fieldtype_t FIELD_INT64 = static_cast<fieldtype_t>(26); // public Source 2 SDK datamap.h, not yet in fieldtype.h

// guess: name. The value of any numeric or text variant as a float; false for a void value, a missing text and other types.
bool VariantToFloat(const CVariant* pValue, float* pflResult) {
    switch (pValue->m_type) {
    case FIELD_VOID:
        *pflResult = 0.0f;
        return false;
    case FIELD_INT64:
        *pflResult = static_cast<float>(pValue->m_nValue64);
        return true;
    case FIELD_UINT64:
        *pflResult = static_cast<float>(pValue->m_u64);
        return true;
    case FIELD_INT32:
        *pflResult = static_cast<float>(pValue->m_nValue);
        return true;
    case FIELD_UINT32:
        *pflResult = static_cast<float>(pValue->m_uValue);
        return true;
    case FIELD_FLOAT32:
        *pflResult = pValue->m_flValue;
        return true;
    case FIELD_FLOAT64:
        *pflResult = static_cast<float>(pValue->m_dValue);
        return true;
    case FIELD_BOOLEAN:
        *pflResult = static_cast<float>(pValue->m_bValue);
        return true;
    case FIELD_CSTRING:
        *pflResult = pValue->m_pszString ? static_cast<float>(V_atof(pValue->m_pszString)) : 0.0f;
        return pValue->m_pszString != nullptr;
    case FIELD_STRING:
        *pflResult = static_cast<float>(V_atof(pValue->m_pszString ? pValue->m_pszString : ""));
        return pValue->m_pszString != nullptr;
    default:
        Warning("No conversion from %s to float now\n", GetFieldTypeName(pValue->m_type));
        return false;
    }
}
