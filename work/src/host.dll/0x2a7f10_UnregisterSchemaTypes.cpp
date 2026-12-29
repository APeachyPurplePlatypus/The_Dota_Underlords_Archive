// src: tier1/schemaregistration.cpp — UnregisterSchemaTypes @ host.dll:0x2a7f10 (93B x3)
#include "source2/tier1/schemaregistration.h"

void UnregisterSchemaTypes(SchemaSystemTypeRegistration_t** ppRegs, int nCount) {
    for (int i = 0; i < nCount; ++i) {
        SchemaSystemTypeRegistration_t* pReg = ppRegs[i];
        if (pReg->m_bRegistered) {
            g_pSchemaRegistry->UnregisterType(pReg);
            pReg->m_bRegistered = false;
        }
    }
}
