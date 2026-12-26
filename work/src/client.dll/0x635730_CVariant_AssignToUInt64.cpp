// src: str "No free conversion of %s variant to %s right now\n", "uint64" (client.dll:0x635730, server.dll:0x2ddfc0);
//      public Source 2 SDK CVariant conversion helper. guess - function name VariantAssignToUInt64.
#include <stdint.h>
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern const char* GetFieldTypeName(int16_t nType); // src: client.dll:0x08ea60, server.dll:0x0a3420; guess: name

constexpr fieldtype_t FIELD_INT64_EXT = static_cast<fieldtype_t>(26);
constexpr fieldtype_t FIELD_VECTOR2D_EXT = static_cast<fieldtype_t>(25);
constexpr fieldtype_t FIELD_VECTOR4D_EXT = static_cast<fieldtype_t>(27);
constexpr fieldtype_t FIELD_QUATERNION_EXT = static_cast<fieldtype_t>(4);
constexpr fieldtype_t FIELD_QANGLE_EXT = static_cast<fieldtype_t>(39);

// client.dll:0x635730 / server.dll:0x2ddfc0 (390 B)
bool VariantAssignToUInt64(const CVariant* pValue, uint64_t* pDest) {
    if (pValue->m_type == FIELD_UINT64) {
        *pDest = pValue->m_u64;
        return true;
    }

    if (pValue->m_type == FIELD_VECTOR ||
        pValue->m_type == FIELD_QUATERNION_EXT ||
        pValue->m_type == FIELD_VECTOR2D_EXT ||
        pValue->m_type == FIELD_VECTOR4D_EXT ||
        pValue->m_type == FIELD_CSTRING ||
        pValue->m_type == FIELD_QANGLE_EXT) {
        Warning("No free conversion of %s variant to %s right now\n", GetFieldTypeName(pValue->m_type), "uint64");
        *pDest = 0;
        return false;
    }

    switch (pValue->m_type) {
    case FIELD_VOID:
        *pDest = 0;
        return false;
    case FIELD_INT32:
        *pDest = static_cast<uint64_t>(pValue->m_nValue);
        return true;
    case FIELD_UINT32:
        *pDest = static_cast<uint64_t>(pValue->m_uValue);
        return true;
    case FIELD_FLOAT32:
        *pDest = static_cast<uint64_t>(pValue->m_flValue);
        return true;
    case FIELD_FLOAT64:
        *pDest = static_cast<uint64_t>(pValue->m_dValue);
        return true;
    case FIELD_CHARACTER:
        *pDest = static_cast<uint64_t>(pValue->m_cValue);
        return true;
    case FIELD_BOOLEAN:
        *pDest = static_cast<uint64_t>(pValue->m_bValue);
        return true;
    case FIELD_INT64_EXT:
        *pDest = static_cast<uint64_t>(pValue->m_nValue64);
        return true;
    case FIELD_UINT64:
        *pDest = pValue->m_u64;
        return true;
    default:
        return false;
    }
}
