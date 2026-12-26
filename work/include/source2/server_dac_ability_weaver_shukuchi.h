#pragma once
// src: RTTI .?AVCDAC_Ability_Weaver_Shukuchi@@ (vtable server.dll:0xcef878, 271 slots, base CDAC_Ability); schema
//      work/schemas/server.dll.json (CDAC_Ability_Weaver_Shukuchi 0x610: m_nProjectileID +0x538,
//      m_vProjectileLocation +0x53c, m_TargetedEntities +0x548, m_nNumTargetsRemaining +0x560); Spawn
//      server.dll:0x144960 loads the ability keys into +0x568..+0x5f8.
// Owner: worker ab2 (2026-11-29).
#include "server_entities.h"

class ISchemaSystemTypeScope;

class CDAC_Ability_Weaver_Shukuchi : public CDAC_Ability {
public:
    CDAC_Ability_Weaver_Shukuchi(); // called by ops 2 and 4 of the schema class ops server.dll:0x1885c0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x144960
    void* FindBestTarget() override;                         // slot 218: server.dll:0x144de0
    bool CheckCastCondition() override;                      // slot 236: server.dll:0x144ce0
    const char* GetIntrinsicModifierName() override;         // slot 238: server.dll:0x144cd0
    void OnSpellStart() override;                            // slot 245: server.dll:0x1450c0
    bool IsInterruptible() override;                         // slot 259: server.dll:0x95290 (false)

    int32_t m_nProjectileID;          // +0x538 src: schema
    Vector m_vProjectileLocation;     // +0x53c src: schema
    CUtlVector<CHandle<CBaseEntity>> m_TargetedEntities; // +0x548 src: schema (name, 24 bytes); guess: element type
    int32_t m_nNumTargetsRemaining;   // +0x560 src: schema
    CUtlVector<int32_t> m_vecSpeed;   // +0x568 src: ability key "speed"
    CUtlVector<int32_t> m_vecRadius;  // +0x580 src: ability key "radius"
    CUtlVector<int32_t> m_vecDamage;  // +0x598 src: ability key "damage"
    CUtlVector<int32_t> m_vecDistanceCells; // +0x5b0 src: ability key "distance_cells"
    CUtlVector<int32_t> m_vecManaPerHit; // +0x5c8 src: ability key "mana_per_hit"
    CUtlVector<float> m_vecDamagePerBurn; // +0x5e0 src: ability key "damage_per_burn"
    CUtlVector<float> m_vecManaBreakDuration; // +0x5f8 src: ability key "mana_break_duration"
};
static_assert(offsetof(CDAC_Ability_Weaver_Shukuchi, m_TargetedEntities) == 0x548, "m_TargetedEntities");
static_assert(offsetof(CDAC_Ability_Weaver_Shukuchi, m_vecSpeed) == 0x568, "m_vecSpeed");
static_assert(offsetof(CDAC_Ability_Weaver_Shukuchi, m_vecManaBreakDuration) == 0x5f8, "m_vecManaBreakDuration");
static_assert(sizeof(CDAC_Ability_Weaver_Shukuchi) == 0x610, "CDAC_Ability_Weaver_Shukuchi size");
