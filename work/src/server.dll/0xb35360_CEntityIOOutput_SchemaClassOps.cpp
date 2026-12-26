// src: RTTI (.?AVCEntityIOOutput@@); schema CEntityIOOutput (sizeof=0x28, scope=entity2);
//      ops dispatcher server.dll:0xb35360 (332 B)
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/entity_io_output.h"

extern void* operator new(size_t nSize);
extern void operator delete(void* pMem, size_t nSize);

extern void VariantCopyTo(const CVariantBase<>* pSrc, CVariantBase<>* pDst); // src: server.dll:0x0a3130

void* CEntityIOOutput_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1: {
        CEntityIOOutput* pOut = static_cast<CEntityIOOutput*>(pDst);
        const CEntityIOOutput* pIn = static_cast<const CEntityIOOutput*>(pSrc);
        pOut->m_pConnections = pIn->m_pConnections;
        pOut->m_pDesc = pIn->m_pDesc;
        VariantCopyTo(&pIn->m_Value, &pOut->m_Value);
        return pDst;
    }
    case 2:
        return new CEntityIOOutput;
    case 3:
        delete static_cast<CEntityIOOutput*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) CEntityIOOutput;
    case 5:
        static_cast<CEntityIOOutput*>(pDst)->~CEntityIOOutput();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CEntityIOOutput*>(pDst)->Schema_DynamicBinding();
    default:
        return nullptr;
    }
}
