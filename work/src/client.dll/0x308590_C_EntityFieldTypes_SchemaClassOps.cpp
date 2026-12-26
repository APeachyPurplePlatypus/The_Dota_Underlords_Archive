// src: RTTI .?AVC_Team@@, .?AVC_RopeKeyframe@@, .?AVCPhysicsDelegate@C_RopeKeyframe@@, .?AVC_PointValueRemapper@@,
//      .?AVC_DAC_NPC@@; schema class bindings of the same names; str "C_BasePlayer", "CHandle", "CUtlVector",
//      "CBitVec", "Vector", "C_RopeKeyframe::CPhysicsDelegate", "C_RopeKeyframe", "ValueRemapperInputType_t",
//      "PlayerSlot_t", "CUtlVectorFixedGrowable", "UnitStatusLabel", "C_DynamicPropClientside"
// Schema class ops of client entity classes whose constructors are out of line (ops 2 / 4 call them) and that register
// field types in op 0: client.dll:0x308590 C_Team (332 B), 0x307cb0 C_RopeKeyframe (344 B), 0x87af50
// C_PointValueRemapper (472 B), 0x62b410 C_DAC_NPC (552 B); and the value class nested in the rope,
// 0x307bb0 C_RopeKeyframe::CPhysicsDelegate (252 B, ops 0..6). Every op-0 result is stored into the m_pSchemaType of the
// field's entry in the class's field table (index = position of the field in the schema class).
#include "source2/client_team.h"
#include "source2/client_rope_keyframe.h"
#include "source2/client_point_value_remapper.h"
#include "source2/client_dac_npc.h"
#include "source2/client_props.h"
#include "source2/tier1/bitvec.h"
#include "source2/tier1/utlstring.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_Team::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef CHandle<C_BasePlayer> Handle_t;
    CSchemaType* pClass = pScope->FindType_DeclaredClass("C_BasePlayer");
    CSchemaType* pElement = pScope->FindType_AtomicT("CHandle", sizeof(Handle_t), alignof(Handle_t), pClass);
    SchemaClassFieldStorage<C_Team>::s_Fields[0].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Handle_t>), alignof(CUtlVector<Handle_t>), sizeof(Handle_t), pElement,
        &CSchemaUtlVectorManipulator<CUtlVector<Handle_t>, Handle_t>::s_Manipulator);
}

inline void C_RopeKeyframe::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_RopeKeyframe> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_AtomicI("CBitVec", sizeof(CBitVec<10>), alignof(CBitVec<10>), 10);
    CSchemaType* pVector = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[11].m_pSchemaType = pScope->FindType_FixedArray(pVector, 10, sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[24].m_pSchemaType = pScope->FindType_DeclaredClass("C_RopeKeyframe::CPhysicsDelegate");
}

inline void C_RopeKeyframe::CPhysicsDelegate::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("C_RopeKeyframe");
    SchemaClassFieldStorage<C_RopeKeyframe::CPhysicsDelegate>::s_Fields[0].m_pSchemaType = pScope->FindType_Ptr(pClass);
}

inline void C_PointValueRemapper::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef CHandle<C_BaseEntity> Handle_t;
    typedef SchemaClassFieldStorage<C_PointValueRemapper> Fields_t;
    Fields_t::s_Fields[3].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperInputType_t");
    Fields_t::s_Fields[10].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperOutputType_t");
    CSchemaType* pClass = pScope->FindType_DeclaredClass("C_BaseEntity");
    CSchemaType* pElement = pScope->FindType_AtomicT("CHandle", sizeof(Handle_t), alignof(Handle_t), pClass);
    Fields_t::s_Fields[11].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Handle_t>), alignof(CUtlVector<Handle_t>), sizeof(Handle_t), pElement,
        &CSchemaUtlVectorManipulator<CUtlVector<Handle_t>, Handle_t>::s_Manipulator);
    Fields_t::s_Fields[12].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperHapticsType_t");
    Fields_t::s_Fields[13].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperMomentumType_t");
    Fields_t::s_Fields[17].m_pSchemaType = pScope->FindType_DeclaredEnum("ValueRemapperRatchetType_t");
    Fields_t::s_Fields[20].m_pSchemaType = pScope->FindType_DeclaredEnum("eLiteralHandType");
}

inline void C_DAC_NPC::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_DAC_NPC> Fields_t;
    typedef CUtlVectorFixedGrowable<CUtlString, 8> AttachmentNames_t;
    typedef CHandle<C_DynamicPropClientside> PropHandle_t;
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_DeclaredClass("PlayerSlot_t");
    CSchemaType* pString = pScope->FindType_Atomic("CUtlString", sizeof(CUtlString), alignof(CUtlString));
    Fields_t::s_Fields[42].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVectorFixedGrowable", sizeof(AttachmentNames_t), alignof(AttachmentNames_t), sizeof(CUtlString), pString,
        &CSchemaUtlVectorManipulator<AttachmentNames_t, CUtlString>::s_Manipulator);
    Fields_t::s_Fields[71].m_pSchemaType = pScope->FindType_DeclaredEnum("UnitStatusLabel");
    CSchemaType* pLabel = pScope->FindType_DeclaredEnum("UnitStatusLabel");
    Fields_t::s_Fields[72].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<UnitStatusLabel>), alignof(CUtlVector<UnitStatusLabel>), sizeof(UnitStatusLabel),
        pLabel, &CSchemaUtlVectorManipulator<CUtlVector<UnitStatusLabel>, UnitStatusLabel>::s_Manipulator);
    Fields_t::s_Fields[73].m_pSchemaType = pScope->FindType_DeclaredClass("ParticleIndex_t");
    Fields_t::s_Fields[76].m_pSchemaType = pScope->FindType_DeclaredClass("DACAbilityID_t");
    CSchemaType* pProp = pScope->FindType_DeclaredClass("C_DynamicPropClientside");
    Fields_t::s_Fields[79].m_pSchemaType = pScope->FindType_AtomicT("CHandle", sizeof(PropHandle_t), alignof(PropHandle_t), pProp);
    Fields_t::s_Fields[82].m_pSchemaType = pScope->FindType_DeclaredClass("DACAbilityID_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_Team>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_RopeKeyframe>(int, void*, const void*);
template void* SchemaVirtualValueClassOpsWithFieldTypes<C_RopeKeyframe::CPhysicsDelegate>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PointValueRemapper>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_DAC_NPC>(int, void*, const void*);
