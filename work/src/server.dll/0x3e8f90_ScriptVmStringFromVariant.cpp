// src: str "ScriptVmStringFromVariant failed to unpack parameter variant type %d\n", "%d", "%llu", "%f", "%lf", "%c", "%s",
//      "%f %f %f" (server.dll:0x3e8f90, 554 B, 3 CHAININFO chunks, inline jump table on the variant type)
// Recipe: game area, 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w205_script_variant.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                                 // src: imp:tier0.dll!Warning

// guess: the destination is a 128-char buffer (every V_snprintf in the body passes 0x80)
bool ScriptVmStringFromVariant(const CEntityInputVariant& value, char* pszBuf) {
    switch (value.m_eType) {
    case FIELD_INT32:
        V_snprintf(pszBuf, 128, "%d", Variant_GetInt(value));
        return true;
    case FIELD_UINT64:
        V_snprintf(pszBuf, 128, "%llu", Variant_GetUInt64(value));
        return true;
    case FIELD_FLOAT32:
        V_snprintf(pszBuf, 128, "%f", Variant_GetFloat(value));
        return true;
    case FIELD_FLOAT64:
        V_snprintf(pszBuf, 128, "%lf", value.m_flDouble);
        return true;
    case FIELD_BOOLEAN:
        V_snprintf(pszBuf, 128, "%d", value.m_bValue);
        return true;
    case FIELD_CHARACTER:
        V_snprintf(pszBuf, 128, "%c", value.m_cValue);
        return true;
    case FIELD_CSTRING:
        V_snprintf(pszBuf, 128, "%s", Variant_GetString(value));
        return true;
    case FIELD_VECTOR: {
        Vector vec = Variant_GetVector(value);
        V_snprintf(pszBuf, 128, "%f %f %f", vec.x, vec.y, vec.z);
        return true;
    }
    default:
        Warning("ScriptVmStringFromVariant failed to unpack parameter variant type %d\n", value.m_eType);
        return false;
    }
}
