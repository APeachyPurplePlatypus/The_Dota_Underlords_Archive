// src: guess - CEntityIdentity::FindOutputs: finds class output and forwards to output component
//      (server.dll:0xb153d0, 327 B, 7-chunk; calls FindClassOutput 0xb32960 and component FindOutputs 0xb3c8e0).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/entity_common.h"
#include "source2/entity_class_init.h"
#include "source2/tier1/utlvector.h"

class CEntityIOOutput;

struct CEntityOutputComponent {
    void FindOutputs(const char* pszName, CUtlVector<CEntityIOOutput*>* pOut); // src: server.dll:0xb3c8e0
};

extern CEntityIOOutput* FindClassOutput(const CEntityClass* pClass, const char* pszName, CEntityInstance* pInstance); // src: server.dll:0xb32960
extern int g_nOutputComponentSlot; // src: server.dll:0x1117ef0

struct CEntityIdentityLookup {
    CEntityInstance* m_pInstance; // +0x00
    CEntityClass* m_pClass;       // +0x08

    void FindOutputs(const char* pszName, CUtlVector<CEntityIOOutput*>* pOut);
};

void CEntityIdentityLookup::FindOutputs(const char* pszName, CUtlVector<CEntityIOOutput*>* pOut) {
    CEntityIOOutput* pOutput = FindClassOutput(m_pClass, pszName, m_pInstance);
    if (pOutput) {
        pOut->AddToTail(pOutput);
    }
    if (m_pInstance) {
        uint16_t nOffset = m_pClass->m_ComponentOffsets[g_nOutputComponentSlot].m_nOffset;
        if (nOffset != 0xFFFFu) {
            CEntityOutputComponent* pComp = *reinterpret_cast<CEntityOutputComponent**>(
                reinterpret_cast<uint8_t*>(m_pInstance) + nOffset);
            if (pComp) {
                pComp->FindOutputs(pszName, pOut);
            }
        }
    }
}
