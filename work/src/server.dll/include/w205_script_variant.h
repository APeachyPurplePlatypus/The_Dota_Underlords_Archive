#pragma once
// src: str "ScriptVmStringFromVariant failed to unpack parameter variant type %d\n" (server.dll .rdata 0xe2e6b0);
//      variant layout and field-type values as in server.dll:0xa35d0 (work/src/server.dll/0x0a35d0_EntityVariant_ToString.cpp,
//      whose CEntityInputVariant body is repeated here unchanged); fieldtype_t values as in include/w212_vscript_desc.h.
// Value readers the script VM glue applies to a variant before formatting it (inlined into the caller).
#include <stdint.h>

#include "../../../include/source2/mathlib_types.h"

enum fieldtype_t : uint8_t {
    FIELD_VOID = 0,
    FIELD_FLOAT32 = 1,
    FIELD_STRING = 2,
    FIELD_VECTOR = 3,
    FIELD_QUATERNION = 4,
    FIELD_INT32 = 5,
    FIELD_BOOLEAN = 6,
    FIELD_INT16 = 7,
    FIELD_CHARACTER = 8,
    FIELD_TYPEUNKNOWN = 29,
    FIELD_CSTRING = 30,
    FIELD_HSCRIPT = 31,
    FIELD_VARIANT = 32,
    FIELD_UINT64 = 33,
    FIELD_FLOAT64 = 34,
    FIELD_UINT32 = 37,
    FIELD_UTLSTRINGTOKEN = 38,
    FIELD_QANGLE = 39,
};

struct CEntityInputVariant {
    union {
        int32_t m_nInt;           // +0x00
        uint32_t m_nUInt;
        float m_flValue;
        double m_flDouble;
        bool m_bValue;
        char m_cValue;
        int64_t m_nInt64;
        uint64_t m_nUInt64;
        const char* m_pszValue;
        const float* m_pFloats;
        uint32_t m_nColor;
    };
    int16_t m_eType;              // +0x08
};

bool FUN_0a35d0(const CEntityInputVariant* pVar, char* pBuf, int nBufSize); // src: server.dll:0xa35d0 (variant to text)

extern Vector vec3_origin;                // src: server.dll:0x12557a0
extern char g_szVariantStringBuffer[512]; // src: server.dll:0x125e370 (static text buffer for converted values)

// Numeric readers accept a float or double payload and convert it.
inline int Variant_GetInt(const CEntityInputVariant& var) {
    if (var.m_eType == FIELD_FLOAT32) {
        return (int)var.m_flValue;
    }
    if (var.m_eType == FIELD_FLOAT64) {
        return (int)var.m_flDouble;
    }
    return var.m_nInt;
}

inline float Variant_GetFloat(const CEntityInputVariant& var) {
    if (var.m_eType == FIELD_FLOAT64) {
        return (float)var.m_flDouble;
    }
    return var.m_flValue;
}

// guess: the shipped reader narrows a double payload through 16 bits (cvttsd2si + movzx) before widening.
inline uint64_t Variant_GetUInt64(const CEntityInputVariant& var) {
    if (var.m_eType == FIELD_FLOAT64) {
        return (uint16_t)var.m_flDouble;
    }
    return var.m_nUInt64;
}

// Text: char pointer as is, string_t-style value with "" for null, anything else converted into the static buffer.
inline const char* Variant_GetString(const CEntityInputVariant& var) {
    if (var.m_eType == FIELD_CSTRING) {
        return var.m_pszValue;
    }
    if (var.m_eType == FIELD_STRING) {
        return var.m_pszValue ? var.m_pszValue : "";
    }
    FUN_0a35d0(&var, g_szVariantStringBuffer, sizeof(g_szVariantStringBuffer));
    return g_szVariantStringBuffer;
}

// A vector payload points at its three floats; a null pointer reads as the origin. Returned by value.
inline Vector Variant_GetVector(const CEntityInputVariant& var) {
    const Vector* pVec = reinterpret_cast<const Vector*>(var.m_pFloats);
    return pVec ? *pVec : vec3_origin;
}
