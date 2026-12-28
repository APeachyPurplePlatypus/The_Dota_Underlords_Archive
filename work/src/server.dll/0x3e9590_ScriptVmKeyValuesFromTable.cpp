// src: named after ScriptVmKeyValueFromVariant (server.dll:0x3e91c0), which it calls for every value. guess: name
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/script_vm_key_values.h"
#include "source2/vscript/script_scope.h"
#include "source2/tier1/keyvalues.h"

// src: public Source 2 SDK public/variant.h CVariantBase::operator=
inline void AssignVariant(CVariant& value, int nValue) {
    value.Clear();
    value.m_nValue = nValue;
    value.m_type = FIELD_INT32;
}

// server.dll:0x3e9590 (642 B)
KeyValues* ScriptVmKeyValuesFromTable(IScriptVM* pVM, const char* /*pszName*/, HSCRIPT hTable) {
    KeyValues* pKV = new KeyValues("");
    if (hTable && pVM) {
        CVariant key;
        CVariant value;
        int nIterator = 0;
        int nCount = pVM->GetNumElements(hTable);
        for (int i = 0; i < nCount; i++) {
            nIterator = pVM->GetKeyValue(hTable, nIterator, &key, &value);

            char szKey[SCRIPT_VALUE_TEXT_SIZE] = {};
            if (key.m_type == FIELD_FLOAT32 || key.m_type == FIELD_FLOAT64) {
                float flKey = key.m_type == FIELD_FLOAT64 ? static_cast<float>(key.m_dValue) : key.m_flValue;
                AssignVariant(key, static_cast<int>(flKey));
            }
            ScriptVmStringFromVariant(key, szKey);
            if (!szKey[0]) {
                g_pScriptVM->ReleaseValue(key);
                g_pScriptVM->ReleaseValue(value);
                continue;
            }

            KeyValues* pSubKey = ScriptVmKeyValueFromVariant(pVM, value);
            if (!pSubKey) {
                pSubKey = new KeyValues("");
            }
            pSubKey->SetName(szKey);
            pKV->AddSubKey(pSubKey);
            g_pScriptVM->ReleaseValue(key);
            g_pScriptVM->ReleaseValue(value);
        }
    }
    return pKV;
}
