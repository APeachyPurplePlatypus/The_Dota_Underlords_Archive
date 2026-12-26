// src: RTTI (.?AVCSchemaAttributeType_Vector@@, .?AVCSchemaAttributeType_Socket@@);
//      disasm server.dll:0x9c8c40 (29 B) / 0x9ce270 (86 B), client.dll:0x91eb00 / 0x925610.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <intrin.h>
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/schema_attr_types_g9.h"

void CSchemaAttributeType_Vector::DestroyValue(SchemaAttrVec3** ppVal) {
    delete *ppVal;
    _InterlockedDecrement(&g_nSchemaAttrVecAllocCount);
}

void CSchemaAttributeType_Socket::ConvertAndAssign(void* pDest, void* pSpec, void* pSrc) {
    ISocketAttributeValue* pVal = nullptr;
    LoadValue(pSrc, &pVal);
    AssignSocketAttributeValue(pDest, pSpec, &pVal);
    delete pVal;
}
