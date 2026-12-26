// src: server.dll:0x22ddd0 (418 B); string "No conversion from %s to uint now\n";
//      callees imp:tier0.dll!V_strtoui64, 0x0a3420 (FieldTypeName), imp:tier0.dll!Warning;
//      switch on CVariantBase::m_type (fieldtype_t, source2/variant.h).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#define SOURCE2_NO_GLOBAL_NEW
#include <limits.h>
#include <stdint.h>
#include "source2/variant.h"

extern "C" __declspec(dllimport) uint64_t V_strtoui64(const char* pStr, char** ppEnd, int nBase); // src: imp:tier0.dll!V_strtoui64
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                              // src: imp:tier0.dll!Warning
const char* FieldTypeName(uint16_t nFieldType); // src: guess - server.dll:0x0a3420

template <typename T>
static inline T ClampMin(const T& a, const T& b)
{
    return a < b ? a : b;
}

static inline bool ConvertStringToUInt32(const char* pStr, uint32_t* pOut)
{
    char* pEnd = nullptr;
    if (pStr) {
        uint64_t uVal = V_strtoui64(pStr, &pEnd, 10);
        *pOut = (uint32_t)(uVal < (uint64_t)UINT32_MAX ? uVal : (uint64_t)UINT32_MAX);
        return pStr[0] != '\0' && pEnd > pStr;
    }
    *pOut = 0;
    return false;
}

// server.dll:0x22ddd0 (418 B)
// src: guess - CVariantBase<CVariantDefaultAllocator>::AssignTo(uint32_t*) / ConvertToUInt32
bool CVariantConvertToUInt32(const CVariant* pVar, uint32_t* pOut)
{
    switch (pVar->m_type) {
    case FIELD_VOID:
        *pOut = 0;
        return false;
    case 0x1a: { // FIELD_INT64
        int64_t nVal = pVar->m_nValue64;
        if (nVal > (int64_t)UINT32_MAX)
            nVal = (int64_t)UINT32_MAX;
        else
            nVal = (nVal >= 0) ? nVal : 0;
        *pOut = (uint32_t)nVal;
        return true;
    }
    case FIELD_UINT64:
        *pOut = (uint32_t)ClampMin<uint64_t>(pVar->m_u64, UINT32_MAX);
        return true;
    case FIELD_BOOLEAN:
        *pOut = pVar->m_bValue;
        return true;
    case FIELD_INT32:
        if (pVar->m_nValue < 0)
            return false;
        *pOut = (uint32_t)pVar->m_nValue;
        return true;
    case FIELD_UINT32:
        *pOut = pVar->m_uValue;
        return true;
    case FIELD_CSTRING:
        return ConvertStringToUInt32(pVar->m_pszString, pOut);
    case FIELD_STRING: {
        const char* pStr = pVar->m_pszString ? pVar->m_pszString : "";
        char* pEnd = nullptr;
        uint64_t uVal = V_strtoui64(pStr, &pEnd, 10);
        *pOut = (uint32_t)(uVal < (uint64_t)UINT32_MAX ? uVal : (uint64_t)UINT32_MAX);
        return pStr[0] != '\0' && pEnd > pStr;
    }
    default:
        Warning("No conversion from %s to uint now\n", FieldTypeName(pVar->m_type));
        return false;
    }
}
