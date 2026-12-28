// src: RTTI .?AVCScriptComponent@@; guess - CScriptComponent::GetOutputDescs
//      (server.dll:0xb3d090, 353 B, 3-chunk; collects EntityIOOutputDesc_t* from m_pNativeOutputs).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/entity_common.h"
#include "source2/entity_io_output.h"
#include "source2/entity_script_component.h"
#include "source2/entity_script_scope.h"
#include "source2/tier1/utlvector.h"

void CScriptComponent::GetOutputDescs(CUtlVector<EntityIOOutputDesc_t*>* pOut) const {
    int nCount = m_pNativeOutputs ? m_pNativeOutputs->m_nCount : 0;
    pOut->EnsureCapacity(pOut->Count() + nCount);
    for (int i = 0; i < nCount; ++i) {
        EntityIOOutputDesc_t* pDesc = m_pNativeOutputs->m_Outputs[i].m_pDesc;
        pOut->AddToTail(pDesc);
    }
}
