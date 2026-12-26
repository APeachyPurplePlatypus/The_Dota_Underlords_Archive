// CBaseAnimating animation-graph parameter setters (baseanimating.cpp range: between CBaseAnimating::HasAnimGraph
// 0x6f50b0 and CBaseAnimating::GetGroundSpeed 0x6f6960).
// src: str "SetGraphParameterBool", "SetGraphParameterInt", "SetGraphParameterFloat", "SetGraphParameterVector"
//      (script bindings; the script wrapper server.dll:0x425f0f calls the first three, 0x4267dc the vector one).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_entities.h"
#include "source2/tier1/utlstring.h"
#include "source2/anim_variant.h"
#include "source2/variant.h"

// ---- server.dll:0x6f6340 (80 B) ----
void CBaseAnimating::SetGraphParameterBool(const char* pszName, bool bValue)
{
    SetGraphParameter(pszName, bValue);
}

// ---- server.dll:0x6f6390 (81 B) ----
void CBaseAnimating::SetGraphParameterFloat(const char* pszName, float flValue)
{
    SetGraphParameter(pszName, flValue);
}

// ---- server.dll:0x6f63f0 (80 B) ----
void CBaseAnimating::SetGraphParameterInt(const char* pszName, int nValue)
{
    SetGraphParameter(pszName, nValue);
}

// ---- server.dll:0x6f6440 (110 B) ----
void CBaseAnimating::SetGraphParameterVector(const char* pszName, const Vector& vValue)
{
    SetGraphParameter(pszName, vValue);
}

static inline float VariantToFloat(const CVariant& value) {
    return value.m_type == FIELD_FLOAT64 ? static_cast<float>(value.m_dValue) : value.m_flValue;
}

static inline int VariantToInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32) {
        return static_cast<int>(value.m_flValue);
    }
    if (value.m_type == FIELD_FLOAT64) {
        return static_cast<int>(value.m_dValue);
    }
    return value.m_nValue;
}

static inline Vector VariantToVector(const CVariant& value) {
    const Vector* pVector = static_cast<const Vector*>(value.m_pData);
    return pVector ? *pVector : vec3_origin;
}

void CBaseAnimating::ScriptSetGraphParameter(const char* pszName, const CVariant& value)
{
    switch (static_cast<fieldtype_t>(value.m_type)) {
    case FIELD_FLOAT32:
    case FIELD_FLOAT64:
        SetGraphParameterFloat(pszName, VariantToFloat(value));
        break;
    case FIELD_BOOLEAN:
        SetGraphParameterBool(pszName, value.m_bValue);
        break;
    case FIELD_INT32:
        SetGraphParameterInt(pszName, VariantToInt(value));
        break;
    case FIELD_VECTOR:
        SetGraphParameterVector(pszName, VariantToVector(value));
        break;
    }
}
