// src: RTTI .?AVC_BaseEntity@@; schema class binding C_BaseEntity (sizeof 0x4d8; field table client.dll 0x1067618,
//      static-member table 0x10ac910); str "CBodyComponent", "CNetworkTransmitComponent", "CRenderComponent",
//      "thinkfunc_t", "CNetworkVelocityVector", "MoveCollide_t", "gender_t", "CParticleProperty",
//      "LatchDirtyPermission_t", "C_BaseEntity"
// client.dll:0x2fda40 (708 B) schema class ops of C_BaseEntity (ops 0, 2..6; constructor C_BaseEntity() 0x7c41e0 out of
// line). Op 0 registers the types of the templated fields: each result goes into the m_pSchemaType of its entry of
// the class's field table (index = position of the field), the last two into entries 3 and 10 of the static-member table.
#include "source2/client_entities.h"
#include "source2/entity_thinkfunc.h"
#include "source2/schemasystem/schema_class_binding.h"

// The registration body is expanded into op 0 in every schema class ops function of the module whatever its size
// (here 16 type-scope calls); with plain `inline` this one stays out of line (216 B instead of 708 B).
// noinline: forceinline, expanded in op 0 of every class ops function (client.dll 0x2fda40, 0x2fecb0, 0x990450)
__forceinline void C_BaseEntity::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BaseEntity> Fields_t;
    typedef SchemaClassStaticFieldStorage<C_BaseEntity> StaticFields_t;
    CSchemaType* pBodyComponent = pScope->FindType_DeclaredClass("CBodyComponent");
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_Ptr(pBodyComponent);
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_DeclaredClass("CNetworkTransmitComponent");
    CSchemaType* pRenderComponent = pScope->FindType_DeclaredClass("CRenderComponent");
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_Ptr(pRenderComponent);
    CSchemaType* pThinkFunc = pScope->FindType_DeclaredClass("thinkfunc_t");
    Fields_t::s_Fields[21].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<thinkfunc_t>), alignof(CUtlVector<thinkfunc_t>), sizeof(thinkfunc_t), pThinkFunc,
        &CSchemaUtlVectorManipulator<CUtlVector<thinkfunc_t>, thinkfunc_t>::s_Manipulator);
    CSchemaType* pInt32 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_INT32);
    Fields_t::s_Fields[28].m_pSchemaType = pScope->FindType_FixedArray(pInt32, 2, sizeof(int32_t), alignof(int32_t));
    CSchemaType* pUint16 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT16);
    Fields_t::s_Fields[29].m_pSchemaType = pScope->FindType_FixedArray(pUint16, 10, sizeof(uint16_t), alignof(uint16_t));
    Fields_t::s_Fields[39].m_pSchemaType = pScope->FindType_DeclaredClass("CNetworkVelocityVector");
    Fields_t::s_Fields[43].m_pSchemaType = pScope->FindType_DeclaredEnum("MoveCollide_t");
    Fields_t::s_Fields[45].m_pSchemaType = pScope->FindType_DeclaredEnum("gender_t");
    Fields_t::s_Fields[62].m_pSchemaType = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT16);
    Fields_t::s_Fields[69].m_pSchemaType = pScope->FindType_DeclaredClass("CParticleProperty");
    StaticFields_t::s_StaticFields[3].m_pSchemaType = pScope->FindType_DeclaredEnum("LatchDirtyPermission_t");
    CSchemaType* pEntity = pScope->FindType_DeclaredClass("C_BaseEntity");
    CSchemaType* pEntityPtr = pScope->FindType_Ptr(pEntity);
    StaticFields_t::s_StaticFields[10].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<C_BaseEntity*>), alignof(CUtlVector<C_BaseEntity*>), sizeof(C_BaseEntity*),
        pEntityPtr, &CSchemaUtlVectorManipulator<CUtlVector<C_BaseEntity*>, C_BaseEntity*>::s_Manipulator);
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_BaseEntity>(int, void*, const void*);
