// src: RTTI .?AVCScriptComponent@@; guess - CScriptComponent::FindOutputs
//      (server.dll:0xb3c8e0, 400 B, 3-chunk; matches dynamic output descriptors by symbol and appends CEntityIOOutput*).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/entity_common.h"
#include "source2/entity_io_output.h"
#include "source2/entity_script_component.h"
#include "source2/entity_script_scope.h"
#include "source2/tier1/utlvector.h"

struct EntityIOOutputDesc_t {
    const char* m_pName;         // +0x00
    uint32_t m_nFlags;           // +0x08
    uint32_t m_nOutputOffset;    // +0x0c
    CUtlSymbolLarge m_symName;   // +0x10
};
static_assert(offsetof(EntityIOOutputDesc_t, m_symName) == 0x10, "EntityIOOutputDesc_t::m_symName");

struct CEntityOutputSymbolTable {
    CUtlSymbolLarge Find(const char* pszName); // src: server.dll:0xb1fe70
};

extern CEntityOutputSymbolTable* g_pEntityOutputSymbolTable; // src: server.dll:0x12538a0

void CScriptComponent::FindOutputs(const char* pszName, CUtlVector<CEntityIOOutput*>* pOut) {
    CUtlSymbolLarge symName = g_pEntityOutputSymbolTable->Find(pszName);
    int nCount = m_pNativeOutputs ? m_pNativeOutputs->m_nCount : 0;
    for (int i = 0; i < nCount; ++i) {
        EntityIOOutputDesc_t* pDesc = m_pNativeOutputs->m_Outputs[i].m_pDesc;
        if (!pDesc->m_symName.m_pString) {
            pDesc->m_symName = g_pEntityOutputSymbolTable->Find(pDesc->m_pName);
        }
        if (pDesc->m_symName.m_pString == symName.m_pString) {
            pOut->AddToTail(&m_pNativeOutputs->m_Outputs[i]);
        }
    }
}
