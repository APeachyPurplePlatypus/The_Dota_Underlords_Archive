// src: RTTI .?AVC_PointClientUIHUD@@, .?AVC_PointClientUIWorldPanel@@, .?AVC_DAC_Underlord@@, .?AVC_ServerRagdoll@@,
//      .?AVC_BaseFlex@@, .?AVC_BaseCombatCharacter@@, .?AVC_EconEntity@@; schema class bindings of the same names; str "CUtlSymbolLarge",
//      "CUtlVector", "UnderlordID_t", "C_SceneEntity", "CHandle", "Vector", "QAngle", "C_BaseFlex::Emphasized_Phoneme",
//      "C_BaseCombatWeapon", "C_EconWearable", "C_BaseCombatCharacter::WaterWakeMode_t", "CAttributeContainer",
//      "EconEntityParticleDisableMode_t", "C_EconEntity::AttachedParticleInfo_t", "C_EconEntity::AttachedModelData_t"
// Schema class ops (ops 0, 2..6) of client entity classes whose constructors are out of line: client.dll:0x7d640
// C_PointClientUIHUD (312 B), 0x81190 C_PointClientUIWorldPanel (312 B), 0x631370 C_DAC_Underlord (320 B), 0x310ae0
// C_ServerRagdoll (384 B), 0x2fe6f0 C_BaseFlex (344 B), 0x2fc830 C_BaseCombatCharacter (452 B), 0x8e1ed0 C_EconEntity (416 B). Op 0 stores each
// registered type into the field's entry of the class's field table.
#include "source2/client_point_client_ui_hud.h"
#include "source2/client_point_hint_ui.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_server_ragdoll.h"
#include "source2/schemasystem/schema_class_binding.h"

class C_SceneEntity;
class C_BaseCombatWeapon;
class C_EconWearable;

inline void C_PointClientUIHUD::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pSymbol = pScope->FindType_Atomic("CUtlSymbolLarge", sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
    SchemaClassFieldStorage<C_PointClientUIHUD>::s_Fields[12].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CUtlSymbolLarge>), alignof(CUtlVector<CUtlSymbolLarge>), sizeof(CUtlSymbolLarge),
        pSymbol, &CSchemaUtlVectorManipulator<CUtlVector<CUtlSymbolLarge>, CUtlSymbolLarge>::s_Manipulator);
}

inline void C_PointClientUIWorldPanel::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pSymbol = pScope->FindType_Atomic("CUtlSymbolLarge", sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
    SchemaClassFieldStorage<C_PointClientUIWorldPanel>::s_Fields[18].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CUtlSymbolLarge>), alignof(CUtlVector<CUtlSymbolLarge>), sizeof(CUtlSymbolLarge),
        pSymbol, &CSchemaUtlVectorManipulator<CUtlVector<CUtlSymbolLarge>, CUtlSymbolLarge>::s_Manipulator);
}

inline void C_DAC_Underlord::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_DAC_Underlord> Fields_t;
    typedef CHandle<C_SceneEntity> SceneHandle_t;
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_DeclaredClass("UnderlordID_t");
    Fields_t::s_Fields[3].m_pSchemaType = pScope->FindType_DeclaredClass("UnderlordID_t");
    CSchemaType* pScene = pScope->FindType_DeclaredClass("C_SceneEntity");
    Fields_t::s_Fields[6].m_pSchemaType = pScope->FindType_AtomicT("CHandle", sizeof(SceneHandle_t), alignof(SceneHandle_t), pScene);
}

inline void C_ServerRagdoll::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_ServerRagdoll> Fields_t;
    CSchemaType* pVector = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVector,
        &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);
    CSchemaType* pAngle = pScope->FindType_Atomic("QAngle", sizeof(QAngle), alignof(QAngle));
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<QAngle>), alignof(CUtlVector<QAngle>), sizeof(QAngle), pAngle,
        &CSchemaUtlVectorManipulator<CUtlVector<QAngle>, QAngle>::s_Manipulator);
}

inline void C_BaseFlex::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BaseFlex> Fields_t;
    CSchemaType* pFloat = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<float>), alignof(CUtlVector<float>), sizeof(float), pFloat,
        &CSchemaUtlVectorManipulator<CUtlVector<float>, float>::s_Manipulator);
    CSchemaType* pPhoneme = pScope->FindType_DeclaredClass("C_BaseFlex::Emphasized_Phoneme");
    Fields_t::s_Fields[24].m_pSchemaType =
        pScope->FindType_FixedArray(pPhoneme, 3, sizeof(Emphasized_Phoneme), alignof(Emphasized_Phoneme));
}

inline void C_BaseCombatCharacter::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BaseCombatCharacter> Fields_t;
    typedef CHandle<C_BaseCombatWeapon> WeaponHandle_t;
    typedef CHandle<C_EconWearable> WearableHandle_t;
    CSchemaType* pWeapon = pScope->FindType_DeclaredClass("C_BaseCombatWeapon");
    CSchemaType* pWeaponHandle = pScope->FindType_AtomicT("CHandle", sizeof(WeaponHandle_t), alignof(WeaponHandle_t), pWeapon);
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<WeaponHandle_t>), alignof(CUtlVector<WeaponHandle_t>), sizeof(WeaponHandle_t),
        pWeaponHandle, &CSchemaUtlVectorManipulator<CUtlVector<WeaponHandle_t>, WeaponHandle_t>::s_Manipulator);
    CSchemaType* pWearable = pScope->FindType_DeclaredClass("C_EconWearable");
    CSchemaType* pWearableHandle =
        pScope->FindType_AtomicT("CHandle", sizeof(WearableHandle_t), alignof(WearableHandle_t), pWearable);
    Fields_t::s_Fields[4].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<WearableHandle_t>), alignof(CUtlVector<WearableHandle_t>), sizeof(WearableHandle_t),
        pWearableHandle, &CSchemaUtlVectorManipulator<CUtlVector<WearableHandle_t>, WearableHandle_t>::s_Manipulator);
    Fields_t::s_Fields[8].m_pSchemaType = pScope->FindType_DeclaredEnum("C_BaseCombatCharacter::WaterWakeMode_t");
}

inline void C_EconEntity::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_EconEntity> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredClass("CAttributeContainer");
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_DeclaredEnum("EconEntityParticleDisableMode_t");
    CSchemaType* pParticleInfo = pScope->FindType_DeclaredClass("C_EconEntity::AttachedParticleInfo_t");
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<AttachedParticleInfo_t>), alignof(CUtlVector<AttachedParticleInfo_t>),
        sizeof(AttachedParticleInfo_t), pParticleInfo,
        &CSchemaUtlVectorManipulator<CUtlVector<AttachedParticleInfo_t>, AttachedParticleInfo_t>::s_Manipulator);
    CSchemaType* pModelData = pScope->FindType_DeclaredClass("C_EconEntity::AttachedModelData_t");
    Fields_t::s_Fields[11].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<AttachedModelData_t>), alignof(CUtlVector<AttachedModelData_t>),
        sizeof(AttachedModelData_t), pModelData,
        &CSchemaUtlVectorManipulator<CUtlVector<AttachedModelData_t>, AttachedModelData_t>::s_Manipulator);
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_PointClientUIHUD>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PointClientUIWorldPanel>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_DAC_Underlord>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_ServerRagdoll>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_BaseFlex>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_BaseCombatCharacter>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_EconEntity>(int, void*, const void*);
