// Script functions of the entity library
// src: client.dll:0xa6c070, 0xa6c8c0, 0xa6c470 (server.dll:0xb3a8c0, 0xb3b110, 0xb3acc0); str "DispatchActivate", "DispatchUpdateOnRemove", "DispatchInput"; public SDK
//      DEFINE_SCRIPT_PROXY_1V / _3V shape
// src: client.dll:0xa6e990, server.dll:0xb3d220; str "GetNativeOutputsForClass"
// src: client.dll:0xa6be90, server.dll:0xb3a6e0; str "CreateEntity"
// src: server.dll:0xb3c4b0 (371 B); RTTI .?AVCScriptComponent@@
// One source: CreateScriptInstance is compiled behind the body of CreateEntity, and CUtlVectorConservative::AddToTail and CScriptScope::Call are called from several places here, so they stay calls.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>

#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/entity_common.h"
#include "source2/entity_script_component.h"
#include "source2/entity_script_scope.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
const char* GetFieldTypeName(uint16_t nType); // src: client.dll:0x8ea60; guess: name

const int16_t FIELD_INT64 = 26; // public Source 2 SDK datamap.h

// public Source 2 SDK CVariantBase::AssignTo(bool*) calls V_StringToBool for both kinds of strings; the same comparisons and the same
// warning stand in client.dll:0x2805bf too.
inline void StringToBool(const char* pszValue, bool* pDest) {
    if (!pszValue || !pszValue[0] || !strcmp(pszValue, "0") || !strcmp(pszValue, "false") || !strcmp(pszValue, "no")) {
        *pDest = false;
    } else if (!strcmp(pszValue, "1") || !strcmp(pszValue, "true") || !strcmp(pszValue, "yes")) {
        *pDest = true;
    } else {
        Warning("Invalid conversion : string '%s' to bool\n", pszValue);
    }
}

// src: public Source SDK 2013 ivscript.h ScriptVariant_t::AssignTo; str "No conversion from %s to bool now\n"
inline void AssignVariantTo(const CVariant& value, bool* pDest) {
    switch (value.m_type) {
    case FIELD_VOID:
        *pDest = false;
        break;
    case FIELD_INT32:
    case FIELD_UINT32:
        *pDest = value.m_nValue != 0;
        break;
    case FIELD_FLOAT32:
        *pDest = value.m_flValue != 0.0f;
        break;
    case FIELD_FLOAT64:
        *pDest = value.m_dValue != 0.0;
        break;
    case FIELD_BOOLEAN:
        *pDest = value.m_bValue;
        break;
    case FIELD_INT64:
    case FIELD_UINT64:
        *pDest = value.m_nValue64 != 0;
        break;
    case FIELD_CSTRING:
        StringToBool(value.m_pszString, pDest);
        break;
    case FIELD_STRING:
        StringToBool(value.m_pszString, pDest);
        break;
    default:
        Warning("No conversion from %s to bool now\n", GetFieldTypeName(value.m_type));
        break;
    }
}

#define DEFINE_SCRIPT_BOOL_PROXY(FuncName, Parameters, ...)                                                 \
    bool CEntityScriptScope::FuncName Parameters {                                                          \
        if (!m_hScriptFunc_##FuncName) {                                                                    \
            if (!g_pScriptVM || !m_hScope) {                                                                \
                m_hScriptFunc_##FuncName = nullptr;                                                         \
                return false;                                                                               \
            }                                                                                               \
            m_hScriptFunc_##FuncName = g_pScriptVM->LookupFunction(#FuncName, m_hScope);                    \
            m_FuncHandles.AddToTail(&m_hScriptFunc_##FuncName);                                             \
        }                                                                                                   \
        if (m_hScriptFunc_##FuncName) {                                                                     \
            CVariant returnValue;                                                                           \
            ScriptStatus_t result = Call(m_hScriptFunc_##FuncName, &returnValue, __VA_ARGS__);              \
            if (result != SCRIPT_ERROR) {                                                                   \
                AssignVariantTo(returnValue, pResult);                                                      \
                returnValue.Clear();                                                                        \
                return true;                                                                                \
            }                                                                                               \
        }                                                                                                   \
        return false;                                                                                       \
    }

DEFINE_SCRIPT_BOOL_PROXY(DispatchActivate, (bool* pResult, const HSCRIPT& hEntity), hEntity)
DEFINE_SCRIPT_BOOL_PROXY(DispatchUpdateOnRemove, (bool* pResult, const HSCRIPT& hEntity), hEntity)
DEFINE_SCRIPT_BOOL_PROXY(DispatchInput, (bool* pResult, const char* const& pszInput, const HSCRIPT& hEntity, const HSCRIPT& hInputData), pszInput, hEntity, hInputData)

inline bool CEntityScriptScope::GetNativeOutputsForClass(CVariant* pResult, const char* const& pszClassName) {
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
            returnValue.AssignTo(pResult);
            returnValue.Clear();
            return true;
        }
    }
    return false;
}

ScriptClassDesc_t* GetScriptDesc(CScriptNativeOutputs* pDummy); // src: server.dll:0xb3b710

CScriptNativeOutputs* CEntityScriptScope::GetNativeOutputs(const char* pszClassName) {
    CVariant result;
    if (GetNativeOutputsForClass(&result, pszClassName) && result.m_type == FIELD_HSCRIPT && result.m_pData) {
        CScriptNativeOutputs* pOutputs = g_pScriptVM->GetInstanceValue<CScriptNativeOutputs>(result);
        g_pScriptVM->ReleaseValue(result);
        if (pOutputs) {
            return pOutputs;
        }
    }
    return nullptr;
}

// src: public Source SDK 2013 ivscript.h ScriptVariant_t::AssignTo, str "No free conversion of %s variant to HSCRIPT right now\n"
inline void AssignVariantTo(const CVariant& value, HSCRIPT* pDest) {
    switch (value.m_type) {
    case FIELD_VOID:
        *pDest = nullptr;
        break;
    case FIELD_HSCRIPT:
        *pDest = static_cast<HSCRIPT>(value.m_pData);
        break;
    default:
        Warning("No free conversion of %s variant to HSCRIPT right now\n", GetFieldTypeName(value.m_type));
        break;
    }
}

template <typename ARG_TYPE_1, typename ARG_TYPE_2>
ScriptStatus_t CEntityScriptScope::Call(HSCRIPT hFunction, CVariant* pReturn, ARG_TYPE_1 arg1, ARG_TYPE_2 arg2) {
    CVariant args[2] = { CVariant(arg1) };
    AssignVariant(args[1], arg2);
    return g_pScriptVM->ExecuteFunction(hFunction, args, 2, pReturn, m_hScope, true);
}

// public SDK DEFINE_SCRIPT_PROXY_2V shape
bool CEntityScriptScope::CreateEntity(HSCRIPT* pResult, const char* const& pszClassName, const HSCRIPT& hInstance) {
    if (!m_hScriptFunc_CreateEntity) {
        if (!g_pScriptVM || !m_hScope) {
            m_hScriptFunc_CreateEntity = nullptr;
            return false;
        }
        m_hScriptFunc_CreateEntity = g_pScriptVM->LookupFunction("CreateEntity", m_hScope);
        m_FuncHandles.AddToTail(&m_hScriptFunc_CreateEntity);
    }
    if (m_hScriptFunc_CreateEntity) {
        CVariant returnValue;
        ScriptStatus_t result = Call(m_hScriptFunc_CreateEntity, &returnValue, pszClassName, hInstance);
        if (result != SCRIPT_ERROR) {
            AssignVariantTo(returnValue, pResult);
            returnValue.Clear();
            return true;
        }
    }
    return false;
}

void* operator new(size_t nSize); // src: server.dll:0x993470

HSCRIPT CEntityScriptScope::CreateScriptInstance(CEntityInstance* pEntity, const char* pszClassName) {
    if (!g_pScriptVM || !m_hScope)
        return nullptr;

    CEntityClass* pClass = static_cast<CEntityClass*>(pEntity->m_pEntity->m_pClass);
    const HSCRIPT hInstance = g_pScriptVM->RegisterInstance(static_cast<ScriptClassDesc_t*>(pClass->m_pScriptDesc), pEntity);
    HSCRIPT hScriptEntity = hInstance;
    if (pszClassName && *pszClassName) {
        char szOverride[512];
        pszClassName = ResolveScriptClassName(pszClassName, szOverride, sizeof(szOverride));
        if (CreateEntity(&hScriptEntity, pszClassName, hInstance)) {
            g_pScriptVM->ReleaseScope(hInstance);
            pEntity->m_CScriptComponent = new CScriptComponent;
            if (pEntity->m_CScriptComponent)
                pEntity->m_CScriptComponent->Init(hScriptEntity, pszClassName);
        } else {
            g_pScriptVM->RemoveInstance(hInstance);
            g_pScriptVM->ReleaseScope(hScriptEntity);
            return nullptr;
        }
    }
    return hScriptEntity;
}
