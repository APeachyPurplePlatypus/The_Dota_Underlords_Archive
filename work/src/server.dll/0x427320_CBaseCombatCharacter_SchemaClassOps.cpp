// src: RTTI (.?AVCBaseCombatCharacter@@), str "Hull_t", "WeaponProficiency_t", "CBaseCombatWeapon",
//      "CBaseCombatCharacter::DamageHistory", "CEconWearable", "CBaseEntity", "CHandle", "CUtlVector",
//      schema CBaseCombatCharacter (sizeof 0xa38, base CBaseFlex); server.dll:0x427320 (680 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CBaseCombatWeapon;
class CEconWearable;

struct DamageHistory_t {
    int m_nDamageType;
    float m_flDamage;
    float m_flTime;
    uint32_t m_nPadding;
    uint64_t m_nAttacker;
};
static_assert(sizeof(DamageHistory_t) == 0x18, "DamageHistory_t size");
static_assert(sizeof(CBaseCombatCharacter) == 0xa38, "CBaseCombatCharacter size");

// src: guess - generated schema class ops for CBaseCombatCharacter (ops 0, 2..6)
void* CBaseCombatCharacter_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;

        SchemaClassFieldStorage<CBaseCombatCharacter>::s_Fields[4].m_pSchemaType =
            pScope->FindType_DeclaredEnum("Hull_t");

        SchemaClassFieldStorage<CBaseCombatCharacter>::s_Fields[14].m_pSchemaType =
            pScope->FindType_DeclaredEnum("WeaponProficiency_t");

        CSchemaType* pWeapon = pScope->FindType_DeclaredClass("CBaseCombatWeapon");
        CSchemaType* pWeaponHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CBaseCombatWeapon>), alignof(CHandle<CBaseCombatWeapon>), pWeapon);
        SchemaClassFieldStorage<CBaseCombatCharacter>::s_Fields[20].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<CHandle<CBaseCombatWeapon>>),
                alignof(CUtlVector<CHandle<CBaseCombatWeapon>>),
                sizeof(CHandle<CBaseCombatWeapon>),
                pWeaponHandle,
                &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CBaseCombatWeapon>>, CHandle<CBaseCombatWeapon>>::s_Manipulator);

        CSchemaType* pDmgHist = pScope->FindType_DeclaredClass("CBaseCombatCharacter::DamageHistory");
        SchemaClassFieldStorage<CBaseCombatCharacter>::s_Fields[24].m_pSchemaType =
            pScope->FindType_FixedArray(pDmgHist, 4, sizeof(DamageHistory_t), alignof(DamageHistory_t));

        CSchemaType* pWearable = pScope->FindType_DeclaredClass("CEconWearable");
        CSchemaType* pWearableHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CEconWearable>), alignof(CHandle<CEconWearable>), pWearable);
        SchemaClassFieldStorage<CBaseCombatCharacter>::s_Fields[30].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<CHandle<CEconWearable>>),
                alignof(CUtlVector<CHandle<CEconWearable>>),
                sizeof(CHandle<CEconWearable>),
                pWearableHandle,
                &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CEconWearable>>, CHandle<CEconWearable>>::s_Manipulator);

        CSchemaType* pEnt = pScope->FindType_DeclaredClass("CBaseEntity");
        CSchemaType* pEntHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CBaseEntity>), alignof(CHandle<CBaseEntity>), pEnt);
        CSchemaType* pEntVec = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector",
            sizeof(CUtlVector<CHandle<CBaseEntity>>),
            alignof(CUtlVector<CHandle<CBaseEntity>>),
            sizeof(CHandle<CBaseEntity>),
            pEntHandle,
            &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CBaseEntity>>, CHandle<CBaseEntity>>::s_Manipulator);
        SchemaClassStaticFieldStorage<CBaseCombatCharacter>::s_StaticFields[3].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<CUtlVector<CHandle<CBaseEntity>>>),
                alignof(CUtlVector<CUtlVector<CHandle<CBaseEntity>>>),
                sizeof(CUtlVector<CHandle<CBaseEntity>>),
                pEntVec,
                &CSchemaUtlVectorManipulator<CUtlVector<CUtlVector<CHandle<CBaseEntity>>>, CUtlVector<CHandle<CBaseEntity>>>::s_Manipulator);

        return pDst;
    }
    case 2:
        return SchemaClassNew<CBaseCombatCharacter>();
    case 3:
        delete static_cast<CBaseCombatCharacter*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<CBaseCombatCharacter>(pDst);
    case 5:
        static_cast<CBaseCombatCharacter*>(pDst)->~CBaseCombatCharacter();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CBaseCombatCharacter*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
