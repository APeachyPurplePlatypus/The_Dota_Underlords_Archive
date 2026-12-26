// KeyValues refresh hooks (CDAC_Modifier vtable slot 69) of item modifiers: each class reads its item values back
// into the members that follow CDAC_Modifier (+0x840) when the modifier is refreshed. A null KeyValues leaves the
// members unchanged. Classes from RTTI, member names from the KeyValues keys each method reads.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// src: RTTI CDAC_Modifier_ManaSponge (CDAC_Modifier vtable slot 69, +0x228); str "damage_taken_mana_gain", "debuff_resist".
class CDAC_Modifier_ManaSponge : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nDamageTakenManaGain; // +0x840 ("damage_taken_mana_gain")
    float m_flDebuffResist;         // +0x844 ("debuff_resist")
};
static_assert(offsetof(CDAC_Modifier_ManaSponge, m_flDebuffResist) == 0x844, "m_flDebuffResist");

// ---- server.dll:0x237330 (82 B) ----
void CDAC_Modifier_ManaSponge::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nDamageTakenManaGain = pKV->GetInt("damage_taken_mana_gain", 0);
    m_flDebuffResist = pKV->GetFloat("debuff_resist", 0.0f);
}

// src: RTTI CDAC_Modifier_TranquilBoots (CDAC_Modifier vtable slot 69, +0x228); str "movement_speed", "health_regen".
class CDAC_Modifier_TranquilBoots : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMovementSpeed; // +0x840 ("movement_speed")
    int32_t m_nHealthRegen;   // +0x844 ("health_regen")
};
static_assert(offsetof(CDAC_Modifier_TranquilBoots, m_nHealthRegen) == 0x844, "m_nHealthRegen");

// ---- server.dll:0x2376c0 (80 B) ----
void CDAC_Modifier_TranquilBoots::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMovementSpeed = pKV->GetInt("movement_speed", 0);
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
}

// src: RTTI CDAC_Modifier_MaskOfMadnessOld (CDAC_Modifier vtable slot 69, +0x228); str "lifesteal_percentage", "attack_speed".
class CDAC_Modifier_MaskOfMadnessOld : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nLifestealPercentage; // +0x840 ("lifesteal_percentage")
    int32_t m_nAttackSpeed;         // +0x844 ("attack_speed")
};
static_assert(offsetof(CDAC_Modifier_MaskOfMadnessOld, m_nAttackSpeed) == 0x844, "m_nAttackSpeed");

// ---- server.dll:0x238590 (80 B) ----
void CDAC_Modifier_MaskOfMadnessOld::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nLifestealPercentage = pKV->GetInt("lifesteal_percentage", 0);
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
}

// src: RTTI CDAC_Modifier_BattleFuryOLD (CDAC_Modifier vtable slot 69, +0x228); str "cleave_damage_pct", "attack_damage".
class CDAC_Modifier_BattleFuryOLD : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nCleaveDamagePct; // +0x840 ("cleave_damage_pct")
    int32_t m_nAttackDamage;    // +0x844 ("attack_damage")
};
static_assert(offsetof(CDAC_Modifier_BattleFuryOLD, m_nAttackDamage) == 0x844, "m_nAttackDamage");

// ---- server.dll:0x238ff0 (80 B) ----
void CDAC_Modifier_BattleFuryOLD::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nCleaveDamagePct = pKV->GetInt("cleave_damage_pct", 0);
    m_nAttackDamage = pKV->GetInt("attack_damage", 0);
}

// src: RTTI CDAC_Modifier_HeartOfTarrasqueOld (CDAC_Modifier vtable slot 69, +0x228); str "health_bonus", "bonus_hp_regen".
class CDAC_Modifier_HeartOfTarrasqueOld : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthBonus; // +0x840 ("health_bonus")
    float m_flBonusHpRegen; // +0x844 ("bonus_hp_regen")
};
static_assert(offsetof(CDAC_Modifier_HeartOfTarrasqueOld, m_flBonusHpRegen) == 0x844, "m_flBonusHpRegen");

// ---- server.dll:0x23c460 (82 B) ----
void CDAC_Modifier_HeartOfTarrasqueOld::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthBonus = pKV->GetInt("health_bonus", 0);
    m_flBonusHpRegen = pKV->GetFloat("bonus_hp_regen", 0.0f);
}

// src: RTTI CDAC_Modifier_AssaultCuirassBuff (CDAC_Modifier vtable slot 69, +0x228); str "attack_speed_buff", "armor_buff".
class CDAC_Modifier_AssaultCuirassBuff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAttackSpeedBuff; // +0x840 ("attack_speed_buff")
    int32_t m_nArmorBuff;       // +0x844 ("armor_buff")
};
static_assert(offsetof(CDAC_Modifier_AssaultCuirassBuff, m_nArmorBuff) == 0x844, "m_nArmorBuff");

// ---- server.dll:0x23cfc0 (80 B) ----
void CDAC_Modifier_AssaultCuirassBuff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAttackSpeedBuff = pKV->GetInt("attack_speed_buff", 0);
    m_nArmorBuff = pKV->GetInt("armor_buff", 0);
}

// src: RTTI CDAC_Modifier_AssaultCuirassDebuff (CDAC_Modifier vtable slot 69, +0x228); str "attack_speed_debuff", "armor_debuff".
class CDAC_Modifier_AssaultCuirassDebuff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAttackSpeedDebuff; // +0x840 ("attack_speed_debuff")
    int32_t m_nArmorDebuff;       // +0x844 ("armor_debuff")
};
static_assert(offsetof(CDAC_Modifier_AssaultCuirassDebuff, m_nArmorDebuff) == 0x844, "m_nArmorDebuff");

// ---- server.dll:0x23d1c0 (80 B) ----
void CDAC_Modifier_AssaultCuirassDebuff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAttackSpeedDebuff = pKV->GetInt("attack_speed_debuff", 0);
    m_nArmorDebuff = pKV->GetInt("armor_debuff", 0);
}

// src: RTTI CDAC_Modifier_Skadi_SlowOLD (CDAC_Modifier vtable slot 69, +0x228); str "cold_movement_speed", "cold_attack_speed".
// The linker folded the identical CDAC_Modifier_Skadi_Slow method into this one (that class's vtable slot
// points at the same code and reads the same keys).
class CDAC_Modifier_Skadi_SlowOLD : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nColdMovementSpeed; // +0x840 ("cold_movement_speed")
    int32_t m_nColdAttackSpeed;   // +0x844 ("cold_attack_speed")
};
static_assert(offsetof(CDAC_Modifier_Skadi_SlowOLD, m_nColdAttackSpeed) == 0x844, "m_nColdAttackSpeed");

// ---- server.dll:0x240e10 (80 B) ----
void CDAC_Modifier_Skadi_SlowOLD::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nColdMovementSpeed = pKV->GetInt("cold_movement_speed", 0);
    m_nColdAttackSpeed = pKV->GetInt("cold_attack_speed", 0);
}

// src: RTTI CDAC_Modifier_WarriorsNeverDie_Hat (CDAC_Modifier vtable slot 69, +0x228); str "invulnerability_duration", "bonus_armor".
class CDAC_Modifier_WarriorsNeverDie_Hat : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    float m_flInvulnerabilityDuration; // +0x840 ("invulnerability_duration")
    int32_t m_nBonusArmor;             // +0x844 ("bonus_armor")
};
static_assert(offsetof(CDAC_Modifier_WarriorsNeverDie_Hat, m_nBonusArmor) == 0x844, "m_nBonusArmor");

// ---- server.dll:0x241750 (82 B) ----
void CDAC_Modifier_WarriorsNeverDie_Hat::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_flInvulnerabilityDuration = pKV->GetFloat("invulnerability_duration", 0.0f);
    m_nBonusArmor = pKV->GetInt("bonus_armor", 0);
}

// src: RTTI CDAC_Modifier_WarlockLifestealAura (CDAC_Modifier vtable slot 69, +0x228); str "spell_lifesteal", "range_in_cells".
class CDAC_Modifier_WarlockLifestealAura : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    float m_flSpellLifesteal; // +0x840 ("spell_lifesteal")
    int32_t m_nRangeInCells;  // +0x844 ("range_in_cells")
};
static_assert(offsetof(CDAC_Modifier_WarlockLifestealAura, m_nRangeInCells) == 0x844, "m_nRangeInCells");

// ---- server.dll:0x2421c0 (82 B) ----
void CDAC_Modifier_WarlockLifestealAura::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_flSpellLifesteal = pKV->GetFloat("spell_lifesteal", 0.0f);
    m_nRangeInCells = pKV->GetInt("range_in_cells", 0);
}

// src: RTTI CDAC_Modifier_AssassinsBlind_Debuff (CDAC_Modifier vtable slot 69, +0x228); str "blind_chance", "mana_gain_reduction".
class CDAC_Modifier_AssassinsBlind_Debuff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nBlindChance;       // +0x840 ("blind_chance")
    int32_t m_nManaGainReduction; // +0x844 ("mana_gain_reduction")
};
static_assert(offsetof(CDAC_Modifier_AssassinsBlind_Debuff, m_nManaGainReduction) == 0x844, "m_nManaGainReduction");

// ---- server.dll:0x244310 (80 B) ----
void CDAC_Modifier_AssassinsBlind_Debuff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBlindChance = pKV->GetInt("blind_chance", 0);
    m_nManaGainReduction = pKV->GetInt("mana_gain_reduction", 0);
}

// src: RTTI CDAC_Modifier_BeastBleed (CDAC_Modifier vtable slot 69, +0x228); str "dot_damage", "dot_duration".
class CDAC_Modifier_BeastBleed : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nDotDamage;  // +0x840 ("dot_damage")
    float m_flDotDuration; // +0x844 ("dot_duration")
};
static_assert(offsetof(CDAC_Modifier_BeastBleed, m_flDotDuration) == 0x844, "m_flDotDuration");

// ---- server.dll:0x2443e0 (82 B) ----
void CDAC_Modifier_BeastBleed::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nDotDamage = pKV->GetInt("dot_damage", 0);
    m_flDotDuration = pKV->GetFloat("dot_duration", 0.0f);
}

// src: RTTI CDAC_Modifier_TrollASPDAura (CDAC_Modifier vtable slot 69, +0x228); str "attack_speed_buff", "range_in_cells".
class CDAC_Modifier_TrollASPDAura : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAttackSpeedBuff; // +0x840 ("attack_speed_buff")
    int32_t m_nRangeInCells;    // +0x844 ("range_in_cells")
};
static_assert(offsetof(CDAC_Modifier_TrollASPDAura, m_nRangeInCells) == 0x844, "m_nRangeInCells");

// ---- server.dll:0x244c20 (80 B) ----
void CDAC_Modifier_TrollASPDAura::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAttackSpeedBuff = pKV->GetInt("attack_speed_buff", 0);
    m_nRangeInCells = pKV->GetInt("range_in_cells", 0);
}

// src: RTTI CDAC_Modifier_SummoningStone (CDAC_Modifier vtable slot 69, +0x228); str "health_bonus", "attack_speed_bonus".
class CDAC_Modifier_SummoningStone : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthBonus;      // +0x840 ("health_bonus")
    int32_t m_nAttackSpeedBonus; // +0x844 ("attack_speed_bonus")
};
static_assert(offsetof(CDAC_Modifier_SummoningStone, m_nAttackSpeedBonus) == 0x844, "m_nAttackSpeedBonus");

// ---- server.dll:0x244d50 (80 B) ----
void CDAC_Modifier_SummoningStone::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthBonus = pKV->GetInt("health_bonus", 0);
    m_nAttackSpeedBonus = pKV->GetInt("attack_speed_bonus", 0);
}

// src: RTTI CDAC_Modifier_BlightStone (CDAC_Modifier vtable slot 69, +0x228); str "debuff_duration", "target_armor".
class CDAC_Modifier_BlightStone : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nDebuffDuration; // +0x840 ("debuff_duration")
    int32_t m_nTargetArmor;    // +0x844 ("target_armor")
};
static_assert(offsetof(CDAC_Modifier_BlightStone, m_nTargetArmor) == 0x844, "m_nTargetArmor");

// ---- server.dll:0x249750 (80 B) ----
void CDAC_Modifier_BlightStone::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nDebuffDuration = pKV->GetInt("debuff_duration", 0);
    m_nTargetArmor = pKV->GetInt("target_armor", 0);
}

// src: RTTI CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff (CDAC_Modifier vtable slot 69, +0x228); str "blast_movement_speed", "blast_attack_speed".
// The linker folded the identical CDAC_Modifier_Item_ShivasGuard_Blast_Debuff method into this one (that class's vtable slot
// points at the same code and reads the same keys).
class CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nBlastMovementSpeed; // +0x840 ("blast_movement_speed")
    int32_t m_nBlastAttackSpeed;   // +0x844 ("blast_attack_speed")
};
static_assert(offsetof(CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff, m_nBlastAttackSpeed) == 0x844, "m_nBlastAttackSpeed");

// ---- server.dll:0x24b2d0 (80 B) ----
void CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBlastMovementSpeed = pKV->GetInt("blast_movement_speed", 0);
    m_nBlastAttackSpeed = pKV->GetInt("blast_attack_speed", 0);
}

// src: RTTI CDAC_Modifier_Hood_Of_DefianceOld (CDAC_Modifier vtable slot 69, +0x228); str "bonus_magical_resistance", "health_regen".
class CDAC_Modifier_Hood_Of_DefianceOld : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nBonusMagicalResistance; // +0x840 ("bonus_magical_resistance")
    int32_t m_nHealthRegen;            // +0x844 ("health_regen")
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_DefianceOld, m_nHealthRegen) == 0x844, "m_nHealthRegen");

// ---- server.dll:0x24b5a0 (80 B) ----
void CDAC_Modifier_Hood_Of_DefianceOld::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusMagicalResistance = pKV->GetInt("bonus_magical_resistance", 0);
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
}

// src: RTTI CDAC_Modifier_SheepstickOLD (CDAC_Modifier vtable slot 69, +0x228); str "sheep_duration", "sheep_movement_speed".
class CDAC_Modifier_SheepstickOLD : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    float m_flSheepDuration;       // +0x840 ("sheep_duration")
    int32_t m_nSheepMovementSpeed; // +0x844 ("sheep_movement_speed")
};
static_assert(offsetof(CDAC_Modifier_SheepstickOLD, m_nSheepMovementSpeed) == 0x844, "m_nSheepMovementSpeed");

// ---- server.dll:0x24e090 (82 B) ----
void CDAC_Modifier_SheepstickOLD::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_flSheepDuration = pKV->GetFloat("sheep_duration", 0.0f);
    m_nSheepMovementSpeed = pKV->GetInt("sheep_movement_speed", 0);
}

// src: RTTI CDAC_Modifier_CraggyCoat (CDAC_Modifier vtable slot 69, +0x228); str "bonus_armor", "attack_speed".
class CDAC_Modifier_CraggyCoat : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nBonusArmor;  // +0x840 ("bonus_armor")
    int32_t m_nAttackSpeed; // +0x844 ("attack_speed")
};
static_assert(offsetof(CDAC_Modifier_CraggyCoat, m_nAttackSpeed) == 0x844, "m_nAttackSpeed");

// ---- server.dll:0x258af0 (80 B) ----
void CDAC_Modifier_CraggyCoat::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusArmor = pKV->GetInt("bonus_armor", 0);
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
}

// src: RTTI CDAC_Modifier_DragonLance (CDAC_Modifier vtable slot 69, +0x228); str "attack_damage", "attack_range".
class CDAC_Modifier_DragonLance : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAttackDamage; // +0x840 ("attack_damage")
    int32_t m_nAttackRange;  // +0x844 ("attack_range")
};
static_assert(offsetof(CDAC_Modifier_DragonLance, m_nAttackRange) == 0x844, "m_nAttackRange");

// ---- server.dll:0x25cff0 (80 B) ----
void CDAC_Modifier_DragonLance::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAttackDamage = pKV->GetInt("attack_damage", 0);
    m_nAttackRange = pKV->GetInt("attack_range", 0);
}

// src: RTTI CDAC_Modifier_HeaddressBuff (CDAC_Modifier vtable slot 69, +0x228); str "health_regen", "defensive_health_regen".
class CDAC_Modifier_HeaddressBuff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthRegen;          // +0x840 ("health_regen")
    int32_t m_nDefensiveHealthRegen; // +0x844 ("defensive_health_regen")
};
static_assert(offsetof(CDAC_Modifier_HeaddressBuff, m_nDefensiveHealthRegen) == 0x844, "m_nDefensiveHealthRegen");

// ---- server.dll:0x26c9b0 (80 B) ----
void CDAC_Modifier_HeaddressBuff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
    m_nDefensiveHealthRegen = pKV->GetInt("defensive_health_regen", 0);
}

// src: RTTI CDAC_Modifier_Headdress_Rot1 (CDAC_Modifier vtable slot 69, +0x228); str "health_regen", "row_radius".
class CDAC_Modifier_Headdress_Rot1 : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthRegen; // +0x840 ("health_regen")
    int32_t m_nRowRadius;   // +0x844 ("row_radius")
};
static_assert(offsetof(CDAC_Modifier_Headdress_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// ---- server.dll:0x26ca70 (80 B) ----
void CDAC_Modifier_Headdress_Rot1::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
    m_nRowRadius = pKV->GetInt("row_radius", 0);
}

// src: RTTI CDAC_Modifier_Hood_Of_Defiance_Rot1 (CDAC_Modifier vtable slot 69, +0x228); str "bonus_magical_resistance", "row_radius".
class CDAC_Modifier_Hood_Of_Defiance_Rot1 : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nBonusMagicalResistance; // +0x840 ("bonus_magical_resistance")
    int32_t m_nRowRadius;              // +0x844 ("row_radius")
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// ---- server.dll:0x26fdd0 (80 B) ----
void CDAC_Modifier_Hood_Of_Defiance_Rot1::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusMagicalResistance = pKV->GetInt("bonus_magical_resistance", 0);
    m_nRowRadius = pKV->GetInt("row_radius", 0);
}

// src: RTTI CDAC_Modifier_Necronomicon (CDAC_Modifier vtable slot 69, +0x228); str "max_units", "summon_unit_id".
class CDAC_Modifier_Necronomicon : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMaxUnits;     // +0x840 ("max_units")
    int32_t m_nSummonUnitId; // +0x844 ("summon_unit_id")
};
static_assert(offsetof(CDAC_Modifier_Necronomicon, m_nSummonUnitId) == 0x844, "m_nSummonUnitId");

// ---- server.dll:0x27ac60 (80 B) ----
void CDAC_Modifier_Necronomicon::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMaxUnits = pKV->GetInt("max_units", 0);
    m_nSummonUnitId = pKV->GetInt("summon_unit_id", 0);
}

// src: RTTI CDAC_Modifier_PaladinSword (CDAC_Modifier vtable slot 69, +0x228); str "attack_damage", "healing_amplify_pct".
class CDAC_Modifier_PaladinSword : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAttackDamage;      // +0x840 ("attack_damage")
    int32_t m_nHealingAmplifyPct; // +0x844 ("healing_amplify_pct")
};
static_assert(offsetof(CDAC_Modifier_PaladinSword, m_nHealingAmplifyPct) == 0x844, "m_nHealingAmplifyPct");

// ---- server.dll:0x281bc0 (80 B) ----
void CDAC_Modifier_PaladinSword::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAttackDamage = pKV->GetInt("attack_damage", 0);
    m_nHealingAmplifyPct = pKV->GetInt("healing_amplify_pct", 0);
}

// src: RTTI CDAC_Modifier_QuellingBlade (CDAC_Modifier vtable slot 69, +0x228); str "damage", "crit_bonus_vs_neutrals".
class CDAC_Modifier_QuellingBlade : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nDamage;              // +0x840 ("damage")
    int32_t m_nCritBonusVsNeutrals; // +0x844 ("crit_bonus_vs_neutrals")
};
static_assert(offsetof(CDAC_Modifier_QuellingBlade, m_nCritBonusVsNeutrals) == 0x844, "m_nCritBonusVsNeutrals");

// ---- server.dll:0x283830 (80 B) ----
void CDAC_Modifier_QuellingBlade::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nDamage = pKV->GetInt("damage", 0);
    m_nCritBonusVsNeutrals = pKV->GetInt("crit_bonus_vs_neutrals", 0);
}

// src: RTTI CDAC_Modifier_Satanic_LifeSteal (CDAC_Modifier vtable slot 69, +0x228); str "life_steal_percent", "attack_damage".
class CDAC_Modifier_Satanic_LifeSteal : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nLifeStealPercent; // +0x840 ("life_steal_percent")
    int32_t m_nAttackDamage;     // +0x844 ("attack_damage")
};
static_assert(offsetof(CDAC_Modifier_Satanic_LifeSteal, m_nAttackDamage) == 0x844, "m_nAttackDamage");

// ---- server.dll:0x2866a0 (80 B) ----
void CDAC_Modifier_Satanic_LifeSteal::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nLifeStealPercent = pKV->GetInt("life_steal_percent", 0);
    m_nAttackDamage = pKV->GetInt("attack_damage", 0);
}

// src: RTTI CDAC_Modifier_VestureOfTheTyrant (CDAC_Modifier vtable slot 69, +0x228); str "ally_zombie_range", "ally_zombie_duration".
class CDAC_Modifier_VestureOfTheTyrant : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nAllyZombieRange;   // +0x840 ("ally_zombie_range")
    float m_flAllyZombieDuration; // +0x844 ("ally_zombie_duration")
};
static_assert(offsetof(CDAC_Modifier_VestureOfTheTyrant, m_flAllyZombieDuration) == 0x844, "m_flAllyZombieDuration");

// ---- server.dll:0x29a0a0 (82 B) ----
void CDAC_Modifier_VestureOfTheTyrant::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nAllyZombieRange = pKV->GetInt("ally_zombie_range", 0);
    m_flAllyZombieDuration = pKV->GetFloat("ally_zombie_duration", 0.0f);
}

// src: RTTI CDAC_Modifier_VitalityBooster_Rot1 (CDAC_Modifier vtable slot 69, +0x228); str "health_bonus", "row_radius".
class CDAC_Modifier_VitalityBooster_Rot1 : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthBonus; // +0x840 ("health_bonus")
    int32_t m_nRowRadius;   // +0x844 ("row_radius")
};
static_assert(offsetof(CDAC_Modifier_VitalityBooster_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// ---- server.dll:0x29b0b0 (80 B) ----
void CDAC_Modifier_VitalityBooster_Rot1::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthBonus = pKV->GetInt("health_bonus", 0);
    m_nRowRadius = pKV->GetInt("row_radius", 0);
}

// src: RTTI CDAC_Modifier_WitlessShako (CDAC_Modifier vtable slot 69, +0x228); str "health_bonus", "mana_gain_pct_decrease".
class CDAC_Modifier_WitlessShako : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nHealthBonus;         // +0x840 ("health_bonus")
    int32_t m_nManaGainPctDecrease; // +0x844 ("mana_gain_pct_decrease")
};
static_assert(offsetof(CDAC_Modifier_WitlessShako, m_nManaGainPctDecrease) == 0x844, "m_nManaGainPctDecrease");

// ---- server.dll:0x29c6d0 (80 B) ----
void CDAC_Modifier_WitlessShako::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthBonus = pKV->GetInt("health_bonus", 0);
    m_nManaGainPctDecrease = pKV->GetInt("mana_gain_pct_decrease", 0);
}
