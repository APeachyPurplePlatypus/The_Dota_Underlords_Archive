// src: server.dll:0xb3d220: asks the script function GetNativeOutputsForClass for the CScriptNativeOutputs object of a
//      class (public SDK DEFINE_SCRIPT_PROXY_1 shape)

#include "source2/vscript/script_scope.h"

class CScriptNativeOutputs; // script class name in client.dll:0xa6cec0
ScriptClassDesc_t* GetScriptDesc(CScriptNativeOutputs* pDummy); // src: server.dll:0xb3b710

class CNativeOutputsScope : public CScriptScope { // guess: name
public:
    CScriptNativeOutputs* GetNativeOutputs(const char* pszClassName); // guess: name

private:
    bool GetNativeOutputsForClass(const char* pszClassName, CVariant* pResult);

    uint64_t m_nUnreferenced18[14];                    // +0x18 guess: use not known
    HSCRIPT m_hScriptFunc_GetNativeOutputsForClass;    // +0x88
};

inline bool CNativeOutputsScope::GetNativeOutputsForClass(const char* pszClassName, CVariant* pResult) {
    if (!m_hScriptFunc_GetNativeOutputsForClass) {
        if (g_pScriptVM && m_hScope) {
            m_hScriptFunc_GetNativeOutputsForClass = g_pScriptVM->LookupFunction("GetNativeOutputsForClass", m_hScope);
            m_FuncHandles.AddToTail(&m_hScriptFunc_GetNativeOutputsForClass);
        } else {
            m_hScriptFunc_GetNativeOutputsForClass = nullptr;
        }
    }
    if (m_hScriptFunc_GetNativeOutputsForClass) {
        CVariant returnValue;
        ScriptStatus_t result = Call(m_hScriptFunc_GetNativeOutputsForClass, &returnValue, pszClassName);
        if (result != SCRIPT_ERROR) {
            returnValue.FUN_000a3130(pResult);
            returnValue.Clear();
            return true;
        }
    }
    return false;
}

CScriptNativeOutputs* CNativeOutputsScope::GetNativeOutputs(const char* pszClassName) {
    CVariant result;
    if (GetNativeOutputsForClass(pszClassName, &result) && result.m_type == FIELD_HSCRIPT && result.m_pData) {
        CScriptNativeOutputs* pOutputs = g_pScriptVM->GetInstanceValue<CScriptNativeOutputs>(result);
        g_pScriptVM->ReleaseValue(result);
        if (pOutputs) {
            return pOutputs;
        }
    }
    return nullptr;
}
