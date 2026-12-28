#pragma once
// The script side of an entity: a script scope, the outputs of its script class and the name of that class.
// src: RTTI .?AVCScriptComponent@@ (server.dll:0xc6e770): CEntityComponent, and CScriptScopeT<CDefScriptAccessorBase, 1> (CScriptScope
//      here) at +0x08; schema CScriptComponent (entity2, 0x38 bytes, m_scriptClassName at +0x30); public Source 2 SDK
//      public/entity2/entitycomponent.h. guess: the other member names
#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/entity_class_inputs.h"
#include "source2/entity_common.h"
#include "source2/entity_io_output.h"
#include "source2/entity_script_scope.h"
#include "source2/tier1/utlvector.h"

// The runtime output instances allocated on a CScriptComponent (+0x28).
// src: read in server.dll:0xb3c8e0 and 0xb3d090; allocated in CScriptComponent::Init (0xb3c250) from CScriptNativeOutputs.
class CScriptNativeOutputList {
public:
    int32_t m_nCount;              // +0x00
    int32_t m_nCapacity;           // +0x04
    CEntityIOOutput m_Outputs[1];  // +0x08
};
static_assert(offsetof(CScriptNativeOutputList, m_Outputs) == 0x08, "CScriptNativeOutputList::m_Outputs");

// The script-exposed output descriptor builder ("CScriptNativeOutputs", server.dll:0xb3b710 / client.dll:0xa6cec0).
// src: server.dll:0xb3c0e0 / client.dll:0xa6d890 (AddOutput), server.dll:0xb3c250 (Init reads count at +0x00).
class CScriptNativeOutputs {
public:
    void Init(int nCount);
    void AddOutput(const char* pszName, const char* pszDescription);

    CUtlVector<EntityIOOutputDesc_t> m_vecOutputs; // +0x00
};

extern CEntityInstance* g_pEntityBeingConstructed; // guess: name; src: server.dll:0x1253818, client.dll:0x111afb8

// The entity a member belongs to. The same constructor (null, then the entity when there is one) is expanded for the networked
// members at client.dll:0x3021ad and 0x252ff0 and for CNetworkVarChainer at server.dll:0xb3e6b0. guess: name
struct EntityBeingConstructedPtr {
    explicit EntityBeingConstructedPtr(CEntityInstance* pEntity) : m_pEntity(nullptr) {
        if (pEntity)
            m_pEntity = pEntity;
    }
    operator CEntityInstance*() const { return m_pEntity; }

    CEntityInstance* m_pEntity;
};

class CScriptComponent : public CEntityComponent, public CScriptScope {
public:
    CScriptComponent() : m_pEntity(g_pEntityBeingConstructed), m_pNativeOutputs(nullptr) {
        m_scriptClassName.m_pString = nullptr;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    datamap_t* GetDataDescMap() override;
    ScriptClassDesc_t* GetScriptDesc() override;

    void Init(HSCRIPT hScriptInstance, const char* pszClassName); // src: server.dll:0xb3c250 guess: name
    void GetInputNames(CUtlVector<const char*>* pNames) const;    // src: client.dll:0xa6e550, server.dll:0xb3cc60 guess: name

    // The outputs with this name, and the descriptions of all outputs. src: server.dll:0xb3c8e0, 0xb3d090 guess: names
    void FindOutputs(const char* pszName, CUtlVector<CEntityIOOutput*>* pOut);
    void GetOutputDescs(CUtlVector<EntityIOOutputDesc_t*>* pOut) const;

    EntityBeingConstructedPtr m_pEntity;       // +0x20
    CScriptNativeOutputList* m_pNativeOutputs; // +0x28
    CUtlSymbolLarge m_scriptClassName;         // +0x30
};
static_assert(offsetof(CScriptComponent, m_pNativeOutputs) == 0x28, "CScriptComponent::m_pNativeOutputs");
static_assert(sizeof(CScriptComponent) == 0x38, "CScriptComponent size");

extern int g_nOutputComponentSlot; // src: server.dll:0x1117ef0
extern void CEntityClass_GetAllOutputs(const CEntityClass*, CUtlVector<EntityClassInit::EntOutput_t*>&); // src: server.dll:0xb330b0
