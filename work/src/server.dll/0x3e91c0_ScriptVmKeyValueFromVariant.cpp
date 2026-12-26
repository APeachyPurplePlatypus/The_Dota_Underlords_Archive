// src: str "ScriptVmKeyValueFromVariant failed to unpack parameter variant type %d\n", "%c", "%f %f %f"
//      (server.dll:0x3e91c0, 976 B, inline jump table on the variant type; sibling of ScriptVmStringFromVariant 0x3e8f90)
// Recipe: game area, 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w205_script_keyvalues.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

KeyValues* ScriptVmKeyValueFromVariant(IScriptVM* pVM, const CEntityInputVariant& value) {
    switch (value.m_eType) {
    case FIELD_INT32: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetInt(nullptr, Variant_GetInt(value));
        return pKV;
    }
    case FIELD_UINT64: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetUint64(nullptr, Variant_GetUInt64(value));
        return pKV;
    }
    case FIELD_FLOAT32:
    case FIELD_FLOAT64: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetFloat(nullptr, Variant_GetFloat(value));
        return pKV;
    }
    case FIELD_BOOLEAN: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetInt(nullptr, value.m_bValue ? 1 : 0);
        return pKV;
    }
    case FIELD_CHARACTER: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetString(nullptr, CFmtStr("%c", value.m_cValue));
        return pKV;
    }
    case FIELD_CSTRING: {
        KeyValues* pKV = new KeyValues("");
        pKV->SetString(nullptr, Variant_GetString(value));
        return pKV;
    }
    case FIELD_VECTOR: {
        KeyValues* pKV = new KeyValues("");
        Vector vec = Variant_GetVector(value);
        pKV->SetString(nullptr, CFmtStr("%f %f %f", vec.x, vec.y, vec.z));
        return pKV;
    }
    case FIELD_HSCRIPT:
        return FUN_3e9590(pVM, "", (HSCRIPT)Variant_GetPtr(value));
    case 0x30: { // guess: raw pointer payload type (the value is stored with SetPtr); name not in the binary
        KeyValues* pKV = new KeyValues("");
        pKV->SetPtr(nullptr, Variant_GetPtr(value));
        return pKV;
    }
    default:
        Warning("ScriptVmKeyValueFromVariant failed to unpack parameter variant type %d\n", value.m_eType);
        return nullptr;
    }
}
