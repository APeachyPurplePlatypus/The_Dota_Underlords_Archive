// src: RTTI .?AVCScriptComponent@@; guess - CScriptComponent::GetOutputDescs
//      (server.dll:0xb3d090, 353 B, 3-chunk; collects EntityIOOutputDesc_t* from m_pNativeOutputs).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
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

void CScriptComponent::GetOutputDescs(CUtlVector<EntityIOOutputDesc_t*>* pOut) const {
    int nCount = m_pNativeOutputs ? m_pNativeOutputs->m_nCount : 0;
    pOut->EnsureCapacity(pOut->Count() + nCount);
    for (int i = 0; i < nCount; ++i) {
        EntityIOOutputDesc_t* pDesc = m_pNativeOutputs->m_Outputs[i].m_pDesc;
        pOut->AddToTail(pDesc);
    }
}
