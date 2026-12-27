#pragma once
// src: RTTI .?AVCScriptComponent@@ and the layout used by GetOutputDescs (server.dll:0xb3d090).
#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/entity_class_inputs.h"
#include "source2/entity_common.h"
#include "source2/entity_io_output.h"
#include "source2/entity_script_scope.h"
#include "source2/tier1/utlvector.h"

struct CScriptNativeOutputs {
    int32_t m_nCount;              // +0x00
    int32_t m_nCapacity;           // +0x04
    CEntityIOOutput m_Outputs[1];  // +0x08
};
static_assert(offsetof(CScriptNativeOutputs, m_Outputs) == 0x08, "CScriptNativeOutputs::m_Outputs");

class CScriptComponent : public CEntityComponent, public CScriptScope {
public:
    void GetOutputDescs(CUtlVector<EntityIOOutputDesc_t*>* pOut) const;

    CEntityInstance* m_pEntity;             // +0x20
    CScriptNativeOutputs* m_pNativeOutputs; // +0x28
    CUtlSymbolLarge m_scriptClassName;      // +0x30
};
static_assert(offsetof(CScriptComponent, m_pNativeOutputs) == 0x28, "CScriptComponent::m_pNativeOutputs");
static_assert(sizeof(CScriptComponent) == 0x38, "CScriptComponent size");

extern int g_nOutputComponentSlot; // src: server.dll:0x1117ef0
extern void CEntityClass_GetAllOutputs(const CEntityClass*, CUtlVector<EntityClassInit::EntOutput_t*>&); // src: server.dll:0xb330b0
