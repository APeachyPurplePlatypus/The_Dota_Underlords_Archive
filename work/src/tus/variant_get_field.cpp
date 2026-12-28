// src: str "No free conversion of %s variant to %s right now\n" (server.dll:0x3c2660, 950 B)
#include <stddef.h>
#include <stdint.h>

#include "source2/color.h"
#include "source2/mathlib/vector.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) void V_StringToColor(Color* pOut, const char* pStr);

extern const char* GetFieldTypeName(int16_t nType);                        // src: server.dll:0xa3420; guess: name
extern bool VariantToFloat(const CVariant* pValue, float* pflResult);      // src: server.dll:0x3c2130; guess: name
extern bool VariantToVector(const CVariant* pValue, Vector* pResult);      // src: server.dll:0x3c1fd0; guess: name
extern bool VariantToInt(const CVariant* pValue, int32_t* pnResult);       // src: server.dll:0x22dc00; guess: name
extern bool VariantToBool(const CVariant* pValue, bool* pbResult);         // src: server.dll:0x22d930; guess: name

constexpr fieldtype_t FIELD_COLOR32 = static_cast<fieldtype_t>(9);    // public Source 2 SDK datamap.h
constexpr fieldtype_t FIELD_INT64 = static_cast<fieldtype_t>(26);     // public Source 2 SDK datamap.h
constexpr fieldtype_t FIELD_RESOURCE = static_cast<fieldtype_t>(28);  // public Source 2 SDK datamap.h

// guess: name. Extracts a typed field value from a CVariant into pOut, converting where supported.
void VariantGetField(const CVariant* pValue, fieldtype_t nType, void* pOut) {
    switch (nType) {
    case FIELD_BOOLEAN:
        VariantToBool(pValue, static_cast<bool*>(pOut));
        break;
    case FIELD_CHARACTER: {
        char* pDst = static_cast<char*>(pOut);
        if (pValue->m_type == FIELD_CHARACTER) {
            *pDst = pValue->m_cValue;
        } else if (pValue->m_type == FIELD_VECTOR || pValue->m_type == FIELD_QUATERNION ||
                   pValue->m_type == FIELD_VECTOR2D || pValue->m_type == FIELD_VECTOR4D ||
                   pValue->m_type == FIELD_CSTRING || pValue->m_type == FIELD_QANGLE) {
            Warning("No free conversion of %s variant to %s right now\n", GetFieldTypeName(pValue->m_type), "character");
            *pDst = 0;
        } else {
            switch (pValue->m_type) {
            case FIELD_VOID: *pDst = 0; break;
            case FIELD_INT32: *pDst = static_cast<char>(pValue->m_nValue); break;
            case FIELD_UINT32: *pDst = static_cast<char>(pValue->m_uValue); break;
            case FIELD_FLOAT32: *pDst = static_cast<char>(pValue->m_flValue); break;
            case FIELD_INT64: *pDst = static_cast<char>(pValue->m_nValue64); break;
            case FIELD_UINT64: *pDst = static_cast<char>(pValue->m_u64); break;
            case FIELD_CHARACTER: *pDst = pValue->m_cValue; break;
            case FIELD_BOOLEAN: *pDst = static_cast<char>(pValue->m_bValue); break;
            case FIELD_FLOAT64: *pDst = static_cast<char>(pValue->m_dValue); break;
            default: break;
            }
        }
        break;
    }
    case FIELD_INT32:
        VariantToInt(pValue, static_cast<int32_t*>(pOut));
        break;
    case FIELD_STRING:
        if (pValue->m_type == FIELD_VOID) {
            *static_cast<uint64_t*>(pOut) = 0;
        } else {
            Warning("No free conversion of %s variant to string_t right now\n", GetFieldTypeName(pValue->m_type));
        }
        break;
    case FIELD_FLOAT32:
        VariantToFloat(pValue, static_cast<float*>(pOut));
        break;
    case FIELD_FLOAT64: {
        double* pDst = static_cast<double*>(pOut);
        if (pValue->m_type == FIELD_FLOAT64) {
            *pDst = pValue->m_dValue;
        } else if (pValue->m_type == FIELD_VECTOR || pValue->m_type == FIELD_QUATERNION ||
                   pValue->m_type == FIELD_VECTOR2D || pValue->m_type == FIELD_VECTOR4D ||
                   pValue->m_type == FIELD_CSTRING || pValue->m_type == FIELD_QANGLE) {
            Warning("No free conversion of %s variant to %s right now\n", GetFieldTypeName(pValue->m_type), "float64");
            *pDst = 0.0;
        } else {
            switch (pValue->m_type) {
            case FIELD_VOID: *pDst = 0.0; break;
            case FIELD_INT32: *pDst = static_cast<double>(pValue->m_nValue); break;
            case FIELD_UINT32: *pDst = static_cast<double>(pValue->m_uValue); break;
            case FIELD_FLOAT32: *pDst = static_cast<double>(pValue->m_flValue); break;
            case FIELD_INT64: *pDst = static_cast<double>(pValue->m_nValue64); break;
            case FIELD_UINT64: *pDst = static_cast<double>(pValue->m_u64); break;
            case FIELD_CHARACTER: *pDst = static_cast<double>(pValue->m_cValue); break;
            case FIELD_BOOLEAN: *pDst = static_cast<double>(pValue->m_bValue); break;
            case FIELD_FLOAT64: *pDst = pValue->m_dValue; break;
            default: break;
            }
        }
        break;
    }
    case FIELD_COLOR32:
        switch (pValue->m_type) {
        case FIELD_STRING:
            if (pValue->m_pszString && pValue->m_pszString[0]) {
                Color clr(0, 0, 0, 0);
                V_StringToColor(&clr, pValue->m_pszString);
                *static_cast<Color*>(pOut) = clr;
            } else {
                *static_cast<uint32_t*>(pOut) = 0;
            }
            break;
        case FIELD_CSTRING:
            if (pValue->m_pszString && pValue->m_pszString[0]) {
                Color clr(0, 0, 0, 0);
                V_StringToColor(&clr, pValue->m_pszString);
                *static_cast<Color*>(pOut) = clr;
            } else {
                *static_cast<uint32_t*>(pOut) = 0;
            }
            break;
        case FIELD_COLOR32:
            *static_cast<uint32_t*>(pOut) = pValue->m_clrValue;
            break;
        default:
            Warning("No free conversion of %s variant to Color right now\n", GetFieldTypeName(pValue->m_type));
            break;
        }
        break;
    case FIELD_VECTOR:
        VariantToVector(pValue, static_cast<Vector*>(pOut));
        break;
    case FIELD_RESOURCE:
        if (pValue->m_type != FIELD_RESOURCE) {
            Warning("No free conversion of %s variant to ResourceHandle_t right now\n", GetFieldTypeName(pValue->m_type));
        } else {
            *static_cast<uint64_t*>(pOut) = pValue->m_u64;
        }
        break;
    default:
        break;
    }
}
