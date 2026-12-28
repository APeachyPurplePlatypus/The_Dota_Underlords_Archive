// src: str "ScriptVmKeyValueToVariant failed to package parameter %s (type %d)\n", "%llu" (server.dll:0x3e8d90, 509 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/fieldtype.h"
#include "source2/script_vm_key_values.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                                 // src: imp:tier0.dll!Warning

// src: public Source 2 SDK public/variant.h CVariantBase::operator=
inline void AssignVariant(CVariant& value, HSCRIPT hScript) { // as in vscript/script_scope.h
    value.Clear();
    value.m_pData = hScript;
    value.m_type = FIELD_HSCRIPT;
}
inline void AssignVariant(CVariant& value, int nValue) {
    value.Clear();
    value.m_nValue = nValue;
    value.m_type = FIELD_INT32;
}
inline void AssignVariant(CVariant& value, const char* pszValue) {
    value.Clear();
    value.m_type = FIELD_CSTRING;
    value.m_pszString = pszValue;
}

// server.dll:0x3e8d90 (509 B)
bool ScriptVmKeyValueToVariant(IScriptVM* pVM, KeyValues* pKV, CVariant& value, char* pszBuf) {
    switch (pKV->GetDataType(nullptr)) {
    case KeyValues::TYPE_NONE:
        AssignVariant(value, ScriptVmTableFromKeyValues(pVM, pKV, nullptr));
        return true;
    case KeyValues::TYPE_STRING:
        AssignVariant(value, pKV->GetString(nullptr, ""));
        return true;
    case KeyValues::TYPE_INT:
        AssignVariant(value, pKV->GetInt());
        return true;
    case KeyValues::TYPE_FLOAT:
        value.SetFloat(pKV->GetFloat());
        return true;
    case KeyValues::TYPE_UINT64:
        V_snprintf(pszBuf, SCRIPT_VALUE_TEXT_SIZE, "%llu", pKV->GetUint64(nullptr, 0));
        AssignVariant(value, pszBuf);
        return true;
    default:
        Warning("ScriptVmKeyValueToVariant failed to package parameter %s (type %d)\n", pKV->GetName(), pKV->GetDataType(nullptr));
        return false;
    }
}
