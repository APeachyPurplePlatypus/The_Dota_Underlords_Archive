// server.dll:0x315640: schema class ops (ops 0, 2..6) of CDAC_Ability_SpiritBreaker_ChargeOfDarkness
// src: schema class binding of the same name (its class ops member points here); members: work/schemas/server.dll.json; str "CDAC_NPC", "CUtlVector"
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CDAC_NPC;

class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    CDAC_Ability_SpiritBreaker_ChargeOfDarkness(); // called by ops 2 and 4
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    Vector m_vProjectileLocation;                      // +0x538
    uint64_t m_aChargeSpecials[(0x5f0 - 0x548) / 8];   // +0x548 ability values, not in the schema
    CDAC_NPC* m_pTarget;                               // +0x5f0
    CUtlVector<CDAC_NPC*> m_vecTrackingProjectileHits; // +0x5f8
    int32_t m_iCurProjectileIndex;                     // +0x610
    Vector m_vTargetLocation;                          // +0x614
    Vector m_vChargeStartPos;                          // +0x620
    bool m_bFinished;                                  // +0x62c
};
static_assert(sizeof(CDAC_Ability_SpiritBreaker_ChargeOfDarkness) == 0x630, "CDAC_Ability_SpiritBreaker_ChargeOfDarkness size");

inline void CDAC_Ability_SpiritBreaker_ChargeOfDarkness::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CDAC_Ability_SpiritBreaker_ChargeOfDarkness> Fields_t;
    CSchemaType* pTargetClass = pScope->FindType_DeclaredClass("CDAC_NPC");
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_Ptr(pTargetClass);
    CSchemaType* pHitClass = pScope->FindType_DeclaredClass("CDAC_NPC");
    CSchemaType* pHit = pScope->FindType_Ptr(pHitClass);
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CDAC_NPC*>), alignof(CUtlVector<CDAC_NPC*>), sizeof(CDAC_NPC*), pHit,
        &CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>::s_Manipulator);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_SpiritBreaker_ChargeOfDarkness>(int, void*, const void*);
