// src: disasm server.dll:0x995a60 / client.dll:0x8e1d30 (244 B x2),
//             server.dll:0x6d7860 / client.dll:0x5b9cc0 (292 B, 3 ch x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/schema_binding_ops_g13.h"

void* SchemaOps_ParticleIndex(int32_t nOp, void* pDst, const void* pSrc) { // src: server.dll:0x995a60, client.dll:0x8e1d30 (244 B)
    switch (nOp) {
    case 0: {
        ISchemaBindingDescriptor* pDesc = static_cast<ISchemaBindingDescriptor*>(pDst);
        g_pSchemaType_ParticleIndex = pDesc->m_pRegistry->FindTypeDeclaredClass("ParticleIndex_t");
        return pDst;
    }
    case 1: {
        *static_cast<ParticleIndexBinding_t*>(pDst) = *static_cast<const ParticleIndexBinding_t*>(pSrc);
        return pDst;
    }
    case 2:
        return new ParticleIndexBinding_t();
    case 3:
        ::operator delete(pDst, sizeof(ParticleIndexBinding_t));
        return (void*)(size_t)1;
    case 4:
        return ::new (pDst) ParticleIndexBinding_t();
    case 5:
        return (void*)(size_t)1;
    case 6:
        return GetSchemaStaticBinding(g_SchemaBinding_ParticleIndex);
    default:
        return nullptr;
    }
}

void* SchemaOps_ConstraintParams(int32_t nOp, void* pDst, const void* pSrc) { // src: server.dll:0x6d7860, client.dll:0x5b9cc0 (292 B, 3 ch)
    switch (nOp) {
    case 0: {
        ISchemaBindingDescriptor* pDesc = static_cast<ISchemaBindingDescriptor*>(pDst);
        ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
        g_pSchemaType_ConstraintAxisLimit = pReg->FindTypeDeclaredClass("constraint_axislimit_t");
        g_pSchemaType_ConstraintBreakableParams = pReg->FindTypeDeclaredClass("constraint_breakableparams_t");
        return pDst;
    }
    case 1: {
        const constraint_hingeparams_t* pFrom = static_cast<const constraint_hingeparams_t*>(pSrc);
        constraint_hingeparams_t* pTo = static_cast<constraint_hingeparams_t*>(pDst);
        pTo->worldPosition.x = pFrom->worldPosition.x;
        pTo->worldPosition.y = pFrom->worldPosition.y;
        pTo->worldPosition.z = pFrom->worldPosition.z;
        pTo->worldAxisDirection.x = pFrom->worldAxisDirection.x;
        pTo->worldAxisDirection.y = pFrom->worldAxisDirection.y;
        pTo->worldAxisDirection.z = pFrom->worldAxisDirection.z;
        pTo->hingeAxis = pFrom->hingeAxis;
        pTo->constraint = pFrom->constraint;
        return pDst;
    }
    case 2:
        return new constraint_hingeparams_t;
    case 3:
        ::operator delete(pDst, sizeof(constraint_hingeparams_t));
        return (void*)(size_t)1;
    case 4:
        return pDst;
    case 5:
        return (void*)(size_t)1;
    case 6:
        return GetSchemaStaticBinding(g_SchemaBinding_ConstraintParams);
    default:
        return nullptr;
    }
}

void* SchemaOps_ByteHandle(int32_t nOp, void* pDst, const void* pSrc) { // src: server.dll:0x99a540, client.dll:0x8e6af0 (212 B)
    switch (nOp) {
    case 0: {
        ISchemaBindingDescriptor* pDesc = static_cast<ISchemaBindingDescriptor*>(pDst);
        g_pSchemaType_ByteHandle = pDesc->m_pRegistry->FindTypeBuiltinById(3);
        return pDst;
    }
    case 1: {
        *static_cast<SchemaByteHandle_t*>(pDst) = *static_cast<const SchemaByteHandle_t*>(pSrc);
        return pDst;
    }
    case 2:
        return new SchemaByteHandle_t();
    case 3:
        ::operator delete(pDst, sizeof(SchemaByteHandle_t));
        return (void*)(size_t)1;
    case 4:
        return ::new (pDst) SchemaByteHandle_t();
    case 5:
        return (void*)(size_t)1;
    case 6:
        return GetSchemaStaticBinding(g_SchemaBinding_ByteHandle);
    default:
        return nullptr;
    }
}

void* SchemaOps_IntHandle(int32_t nOp, void* pDst, const void* pSrc) { // src: server.dll:0x3e0880, client.dll:0x29dc70 (216 B)
    switch (nOp) {
    case 0: {
        ISchemaBindingDescriptor* pDesc = static_cast<ISchemaBindingDescriptor*>(pDst);
        g_pSchemaType_IntHandle = pDesc->m_pRegistry->FindTypeBuiltinById(7);
        return pDst;
    }
    case 1: {
        *static_cast<SchemaIntHandle_t*>(pDst) = *static_cast<const SchemaIntHandle_t*>(pSrc);
        return pDst;
    }
    case 2:
        return new SchemaIntHandle_t();
    case 3:
        ::operator delete(pDst, sizeof(SchemaIntHandle_t));
        return (void*)(size_t)1;
    case 4:
        return ::new (pDst) SchemaIntHandle_t();
    case 5:
        return (void*)(size_t)1;
    case 6:
        return GetSchemaStaticBinding(g_SchemaBinding_IntHandle);
    default:
        return nullptr;
    }
}
