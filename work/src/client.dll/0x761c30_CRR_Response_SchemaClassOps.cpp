// src: schema CRR_Response (client.dll:0x761c30, server.dll:0x7831d0, 428 B, sizeof=0x1f0);
//      work/include/source2/response_types.h; public Source SDK game/shared/response_types.h.
// Schema class ops for value class CRR_Response (ops 0..6, static binding, unsized delete).

#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/response_types.h"
#include "source2/schemasystem/schema_class_binding.h"

static void CRR_Response_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CRR_Response> Fields_t;
    typedef CUtlVector<char*> CriteriaVec_t;

    CSchemaType* pChar = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_CHAR);
    Fields_t::s_Fields[1].m_pSchemaType =
        pScope->FindType_FixedArray(pChar, 192, sizeof(char), alignof(char));

    CSchemaType* pChar2 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_CHAR);
    Fields_t::s_Fields[2].m_pSchemaType =
        pScope->FindType_FixedArray(pChar2, 128, sizeof(char), alignof(char));

    CSchemaType* pChar3 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_CHAR);
    CSchemaType* pCharPtr = pScope->FindType_Ptr(pChar3);
    Fields_t::s_Fields[9].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CriteriaVec_t), alignof(CriteriaVec_t), sizeof(char*), pCharPtr,
        &CSchemaUtlVectorManipulator<CriteriaVec_t, char*>::s_Manipulator);
}

// src: guess - schema class ops dispatcher for CRR_Response (ops 0..6)
void* CRR_Response_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        CRR_Response_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 1:
        *static_cast<CRR_Response*>(pDst) = *static_cast<const CRR_Response*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<CRR_Response>();
    case 3: {
        CRR_Response* pObj = static_cast<CRR_Response*>(pDst);
        if (pObj) {
            pObj->~CRR_Response();
            ::operator delete(pObj);
        }
        return reinterpret_cast<void*>(1);
    }
    case 4:
        return SchemaClassConstruct<CRR_Response>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<CRR_Response*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<CRR_Response>::s_Binding);
    }
    return nullptr;
}
