// The script functions "GetClassNameOverride" and "GetInputsForScriptClass" and the two functions that expand their proxies.
// src: client.dll:0xa6ebb0, server.dll:0xb3d440 (521 B); str "GetClassNameOverride"
//      client.dll:0xa6e550, server.dll:0xb3cc60 (1064 B); str "GetInputsForScriptClass": NOT MATCHING, no row. Open: registers around the
//      two expanded growth loops (36 lines of the listing). It stands here because both proxies call the same Call<const char*>, which the
//      compiler expands into the only caller when there is just one, and then the proxy is no longer expanded.
//      Ours has 1080 B. Without it ResolveScriptClassName has 273 B instead of 521 and does not match.
#include <string.h>

#include "source2/entity_common.h"
#include "source2/entity_script_component.h"
#include "source2/entity_script_scope.h"
#include "source2/variant_impl.h"

#define DEFINE_SCRIPT_VARIANT_PROXY(FuncName)                                                               \
    inline bool CEntityScriptScope::FuncName(CVariant* pResult, const char* const& pszClassName) {          \
        if (!m_hScriptFunc_##FuncName) {                                                                    \
            if (g_pScriptVM && m_hScope) {                                                                  \
                m_hScriptFunc_##FuncName = g_pScriptVM->LookupFunction(#FuncName, m_hScope);                \
                m_FuncHandles.AddToTail(&m_hScriptFunc_##FuncName);                                         \
            } else {                                                                                        \
                m_hScriptFunc_##FuncName = nullptr;                                                         \
            }                                                                                               \
        }                                                                                                   \
        if (m_hScriptFunc_##FuncName) {                                                                     \
            CVariant returnValue;                                                                           \
            ScriptStatus_t result = Call(m_hScriptFunc_##FuncName, &returnValue, pszClassName);             \
            if (result != SCRIPT_ERROR) {                                                                   \
                returnValue.AssignTo(pResult);                                                              \
                returnValue.Clear();                                                                        \
                return true;                                                                                \
            }                                                                                               \
        }                                                                                                   \
        return false;                                                                                       \
    }

DEFINE_SCRIPT_VARIANT_PROXY(GetClassNameOverride)
DEFINE_SCRIPT_VARIANT_PROXY(GetInputsForScriptClass)

const char* CEntityScriptScope::ResolveScriptClassName(const char* pszClassName, char* pszBuffer, int nBufferSize) {
    if (g_pScriptVM && m_hScope) {
        CVariant result;
        if (GetClassNameOverride(&result, pszClassName)) {
            _V_strncpy(pszBuffer, result.ToString(), nBufferSize);
            return pszBuffer;
        }
    }
    return pszClassName;
}

void CScriptComponent::GetInputNames(CUtlVector<const char*>* pNames) const {
    CVariant result;
    if (!g_EntityScriptScope.GetInputsForScriptClass(&result, m_scriptClassName.String()))
        return;
    HSCRIPT hInputs = result;
    if (hInputs) {
        int nInputs = g_pScriptVM->GetArrayCount(hInputs);
        pNames->EnsureCapacity(pNames->Count() + nInputs);
        for (int i = 0; i < nInputs; i++) {
            CVariant name;
            if (g_pScriptVM->GetValue(hInputs, i, &name))
                pNames->AddToTail(g_pEntitySystem->AllocPooledString(name.ToString()).String());
        }
        g_pScriptVM->ReleaseValue(result);
    }
}
