// The script instance of an entity
// src: server.dll:0xb3c4b0 (371 B), 0xb3a6e0 (480 B); str "CreateEntity"; RTTI .?AVCScriptComponent@@
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/entity_common.h"
#include "source2/entity_script_scope.h"

void* operator new(size_t nSize); // src: server.dll:0x993470

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
const char* GetFieldTypeName(int16_t nType); // src: server.dll:0xa3420; guess: name

class CScriptNativeOutputs;

extern CEntityInstance* g_pEntityBeingConstructed; // guess: name; src: server.dll:0x1253818

// guess: name. The entity a member belongs to, as the constructor of every networked member takes it (client.dll:0x302190)
struct EntityBeingConstructedPtr {
    explicit EntityBeingConstructedPtr(CEntityInstance* pEntity) : m_pEntity(nullptr) {
        if (pEntity)
            m_pEntity = pEntity;
    }
    CEntityInstance* m_pEntity;
};

// schema class (entity2 scope, 0x38 bytes, m_scriptClassName at +0x30); RTTI (server.dll:0xc6e770): CEntityComponent, and
// CScriptScopeT<CDefScriptAccessorBase, 1> (CScriptScope here) at +0x08. guess: the other member names
class CScriptComponent : public CEntityComponent, public CScriptScope {
public:
    CScriptComponent() : m_Entity(g_pEntityBeingConstructed), m_pNativeOutputs(nullptr) {
        m_scriptClassName.m_pString = nullptr;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    datamap_t* GetDataDescMap() override;
    ScriptClassDesc_t* GetScriptDesc() override;

    void Init(HSCRIPT hScriptInstance, const char* pszClassName); // src: server.dll:0xb3c250 guess: name

    EntityBeingConstructedPtr m_Entity;     // +0x20
    CScriptNativeOutputs* m_pNativeOutputs; // +0x28
    CUtlSymbolLarge m_scriptClassName;      // +0x30
};
static_assert(sizeof(CScriptComponent) == 0x38, "CScriptComponent size");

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
