// src: RTTI .?AVCEnvBeam@@, .?AVCPropHMDAvatar@@, .?AVCPointValueRemapper@@; schema classes of the same names;
//      str "Touch_t", "CPropVRHand", "CPointWorldText", "CHandle", "CBaseEntity", "CUtlVector",
//      "ValueRemapperInputType_t", "ValueRemapperOutputType_t", "ValueRemapperHapticsType_t",
//      "ValueRemapperMomentumType_t", "ValueRemapperRatchetType_t", "eLiteralHandType".
// Schema class ops (ops 0, 2..6) of three entity classes: explicit instantiations of the shared template.
//   server.dll:0x82d9d0 (436 B) CEnvBeam            (inline constructor after CBeam() 0x7f4170)
//   server.dll:0x916d10 (648 B) CPropHMDAvatar      (inline constructor after CPropVRTrackedObject() 0x91f730)
//   server.dll:0x910d60 (472 B) CPointValueRemapper (constructor 0x90cab0)
// Op 0 stores each resolved field type into that field's entry of the class's field table (index = position of
// the field in the schema class).
#include "source2/server_env_beam.h"
#include "source2/server_prop_hmd_avatar.h"
#include "source2/server_point_value_remapper.h"
#include "source2/tier1/utlvector.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CEnvBeam::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CEnvBeam>::s_Fields[15].m_pSchemaType = pScope->FindType_DeclaredEnum("Touch_t");
}

inline void CPropHMDAvatar::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pLiteralSlot = pScope->FindType_DeclaredBuiltin(7);
    SchemaClassFieldStorage<CPropHMDAvatar>::s_Fields[0].m_pSchemaType =
        pScope->FindType_FixedArray(pLiteralSlot, 2, sizeof(int32_t), alignof(int32_t));
    CSchemaType* pLogicalSlot = pScope->FindType_DeclaredBuiltin(7);
    SchemaClassFieldStorage<CPropHMDAvatar>::s_Fields[1].m_pSchemaType =
        pScope->FindType_FixedArray(pLogicalSlot, 2, sizeof(int32_t), alignof(int32_t));
    CSchemaType* pHandClass = pScope->FindType_DeclaredClass("CPropVRHand");
    CSchemaType* pHandHandle =
        pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CPropVRHand>), alignof(CHandle<CPropVRHand>), pHandClass);
    SchemaClassFieldStorage<CPropHMDAvatar>::s_Fields[2].m_pSchemaType =
        pScope->FindType_FixedArray(pHandHandle, 4, sizeof(CHandle<CPropVRHand>), alignof(CHandle<CPropVRHand>));
    CSchemaType* pTextClass = pScope->FindType_DeclaredClass("CPointWorldText");
    SchemaClassFieldStorage<CPropHMDAvatar>::s_Fields[3].m_pSchemaType = pScope->FindType_AtomicT(
        "CHandle", sizeof(CHandle<CPointWorldText>), alignof(CHandle<CPointWorldText>), pTextClass);
}

inline void CPointValueRemapper::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef CHandle<CBaseEntity> Handle_t;
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[2].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperInputType_t");
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[11].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperOutputType_t");
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CBaseEntity");
    CSchemaType* pElement = pScope->FindType_AtomicT("CHandle", sizeof(Handle_t), alignof(Handle_t), pClass);
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[16].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Handle_t>), alignof(CUtlVector<Handle_t>), sizeof(Handle_t), pElement,
        &CSchemaUtlVectorManipulator<CUtlVector<Handle_t>, Handle_t>::s_Manipulator);
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[17].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperHapticsType_t");
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[18].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperMomentumType_t");
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[22].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperRatchetType_t");
    SchemaClassFieldStorage<CPointValueRemapper>::s_Fields[25].m_pSchemaType = pScope->FindType_DeclaredEnum("eLiteralHandType");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CEnvBeam>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPropHMDAvatar>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointValueRemapper>(int, void*, const void*);
