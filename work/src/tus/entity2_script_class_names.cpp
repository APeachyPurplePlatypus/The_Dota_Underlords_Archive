// src: server.dll:0xb1b2d0, 0xb1b500, 0xb1b730: script functions that map between script, native and designer class
//      names (public SDK DEFINE_SCRIPT_PROXY_1 shape)

#include "source2/vscript/script_scope.h"

#define DECLARE_SCRIPT_STRING_PROXY(FuncName) \
    HSCRIPT m_hScriptFunc_##FuncName;         \
    bool FuncName(CUtlString* pResult, const char* const& pszName)

#define DEFINE_SCRIPT_STRING_PROXY(ClassName, FuncName)                                         \
    bool ClassName::FuncName(CUtlString* pResult, const char* const& pszName) {                            \
        if (!m_hScriptFunc_##FuncName) {                                                        \
            if (!g_pScriptVM || !m_hScope) {                                                    \
                m_hScriptFunc_##FuncName = nullptr;                                             \
                return false;                                                                   \
            }                                                                                   \
            m_hScriptFunc_##FuncName = g_pScriptVM->LookupFunction(#FuncName, m_hScope);        \
            m_FuncHandles.AddToTail(&m_hScriptFunc_##FuncName);                                 \
        }                                                                                       \
        if (m_hScriptFunc_##FuncName) {                                                         \
            CVariant returnValue;                                                               \
            ScriptStatus_t result = Call(m_hScriptFunc_##FuncName, &returnValue, pszName);      \
            if (result != SCRIPT_ERROR) {                                                       \
                AssignVariantToString(returnValue, pResult);                                    \
                returnValue.Clear();                                                            \
                return true;                                                                    \
            }                                                                                   \
        }                                                                                       \
        return false;                                                                           \
    }

class CEntityScriptClassNames : public CScriptScope { // guess: name
public:
    uint64_t m_nUnreferenced18; // +0x18 guess: use not known
    DECLARE_SCRIPT_STRING_PROXY(GetScriptClassForDesignerName); // +0x20
    DECLARE_SCRIPT_STRING_PROXY(GetDesignerNameForScriptClass); // +0x28
    DECLARE_SCRIPT_STRING_PROXY(GetNativeClassForScriptClass);  // +0x30
};

DEFINE_SCRIPT_STRING_PROXY(CEntityScriptClassNames, GetDesignerNameForScriptClass)
DEFINE_SCRIPT_STRING_PROXY(CEntityScriptClassNames, GetNativeClassForScriptClass)
DEFINE_SCRIPT_STRING_PROXY(CEntityScriptClassNames, GetScriptClassForDesignerName)
