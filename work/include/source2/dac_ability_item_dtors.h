#pragma once
// src: RTTI + schema (work/schemas/server.dll.json: CDAC_Ability_Puck_IllusoryOrb 0x5b0,
//            CDAC_Ability_Viper_3star 0x5b8, CDAC_Item_BloodboundHat 0x5c0, CDAC_Item_ForceStaff 0x618);
//      disasm server.dll:0x1824b0, 0x18c8e0, 0x254280, 0x260860 (52 B x4 scalar deleting dtors).
// Standalone Source 2 CDAC_Ability_* / CDAC_Item_* scalar deleting destructor header
// (reads frozen dac_item_dtors.h & server_entities.h read-only; zero ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "dac_item_dtors.h"
#include "server_dac_particlemgr.h" // ParticleIndex_t

class ISchemaSystemTypeScope;

class CDAC_Ability_Puck_IllusoryOrb : public CDAC_Ability {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CDAC_Ability_Puck_IllusoryOrb();
    virtual ~CDAC_Ability_Puck_IllusoryOrb() override;
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xee0a0
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0xee850
    CUtlVector<int32_t> m_vecRadius;      // +0x538 src: ability keys loaded by Spawn server.dll:0xee0a0
    CUtlVector<int32_t> m_vecMaxDistance; // +0x550
    CUtlVector<int32_t> m_vecDamage;      // +0x568
    CUtlVector<int32_t> m_vecOrbSpeed;    // +0x580
    int32_t m_iProjectile;         // +0x598 (schema: m_iProjectile; 0xee850 writes 32 bits)
    alignas(8) uint8_t m_ViewerTimer[16]; // +0x5a0 (schema: m_ViewerTimer, a CountdownTimer: 8-byte aligned by its vtable pointer)
};
static_assert(offsetof(CDAC_Ability_Puck_IllusoryOrb, m_iProjectile) == 0x598, "CDAC_Ability_Puck_IllusoryOrb::m_iProjectile");
static_assert(offsetof(CDAC_Ability_Puck_IllusoryOrb, m_ViewerTimer) == 0x5a0, "CDAC_Ability_Puck_IllusoryOrb::m_ViewerTimer");
static_assert(sizeof(CDAC_Ability_Puck_IllusoryOrb) == 0x5b0, "CDAC_Ability_Puck_IllusoryOrb size");

class CDAC_Ability_Viper_3star : public CDAC_Ability {
public:
    CDAC_Ability_Viper_3star();
    virtual ~CDAC_Ability_Viper_3star() override;
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0x178040
    CUtlVector<float> m_vecDebuffDuration;       // +0x538 src: ability keys loaded by Spawn server.dll:0x177dc0
    CUtlVector<int32_t> m_vecDamage;             // +0x550
    CUtlVector<int32_t> m_vecBonusMovementSpeed; // +0x568
    CUtlVector<int32_t> m_vecBonusAttackSpeed;   // +0x580
    CUtlVector<int32_t> m_vecProjectileSpeed;    // +0x598
    ParticleIndex_t m_nFXIndex;    // +0x5b0 (schema: m_nFXIndex)
};
static_assert(offsetof(CDAC_Ability_Viper_3star, m_nFXIndex) == 0x5b0, "CDAC_Ability_Viper_3star::m_nFXIndex");
static_assert(sizeof(CDAC_Ability_Viper_3star) == 0x5b8, "CDAC_Ability_Viper_3star size");

class CDAC_Item_BloodboundHat : public CDAC_Item {
public:
    CDAC_Item_BloodboundHat();
    virtual ~CDAC_Item_BloodboundHat() override;
    CUtlVectorRaw m_vecSpecial[3]; // +0x578..+0x5c0
};
static_assert(sizeof(CDAC_Item_BloodboundHat) == 0x5c0, "CDAC_Item_BloodboundHat size");

class CDAC_Item_ForceStaff : public CDAC_Item {
public:
    CDAC_Item_ForceStaff();
    virtual ~CDAC_Item_ForceStaff() override;
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x25f1c0
    CUtlVectorRaw m_vecSpecial[6]; // +0x578..+0x608
    uint8_t m_vPushPosition[16];   // +0x608 (schema: m_vPushPosition)
};
static_assert(offsetof(CDAC_Item_ForceStaff, m_vPushPosition) == 0x608, "CDAC_Item_ForceStaff::m_vPushPosition");
static_assert(sizeof(CDAC_Item_ForceStaff) == 0x618, "CDAC_Item_ForceStaff size");
