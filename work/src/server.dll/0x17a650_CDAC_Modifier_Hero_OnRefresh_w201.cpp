// KeyValues refresh hooks (CDAC_Modifier vtable slot 69) of hero-ability modifiers: each class reads its ability
// values back into the members that follow CDAC_Modifier (+0x840) when the modifier is refreshed. A null KeyValues
// leaves the members unchanged. Classes from RTTI, member names from the KeyValues keys each method reads.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// src: RTTI CDAC_Modifier_DrowRanger_FrostArrows_Slow (CDAC_Modifier vtable slot 69, +0x228); str "move_speed_loss", "attack_speed_loss".
class CDAC_Modifier_DrowRanger_FrostArrows_Slow : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMoveSpeedLoss;   // +0x840 ("move_speed_loss")
    int32_t m_nAttackSpeedLoss; // +0x844 ("attack_speed_loss")
};
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrows_Slow, m_nAttackSpeedLoss) == 0x844, "m_nAttackSpeedLoss");

// ---- server.dll:0x17a650 (80 B) ----
void CDAC_Modifier_DrowRanger_FrostArrows_Slow::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMoveSpeedLoss = pKV->GetInt("move_speed_loss", 0);
    m_nAttackSpeedLoss = pKV->GetInt("attack_speed_loss", 0);
}

// src: RTTI CDAC_Modifier_Lich_FrostShield (CDAC_Modifier vtable slot 69, +0x228); str "radius", "damage_reduction".
class CDAC_Modifier_Lich_FrostShield : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nRadius;          // +0x840 ("radius")
    int32_t m_nDamageReduction; // +0x844 ("damage_reduction")
};
static_assert(offsetof(CDAC_Modifier_Lich_FrostShield, m_nDamageReduction) == 0x844, "m_nDamageReduction");

// ---- server.dll:0x306f90 (80 B) ----
void CDAC_Modifier_Lich_FrostShield::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nRadius = pKV->GetInt("radius", 0);
    m_nDamageReduction = pKV->GetInt("damage_reduction", 0);
}

// src: RTTI CDAC_Modifier_Spectre_SpectralDagger_Slow (CDAC_Modifier vtable slot 69, +0x228); str "move_slow_pct", "attack_slow".
class CDAC_Modifier_Spectre_SpectralDagger_Slow : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMoveSlowPct; // +0x840 ("move_slow_pct")
    int32_t m_nAttackSlow;  // +0x844 ("attack_slow")
};
static_assert(offsetof(CDAC_Modifier_Spectre_SpectralDagger_Slow, m_nAttackSlow) == 0x844, "m_nAttackSlow");

// ---- server.dll:0x30beb0 (80 B) ----
void CDAC_Modifier_Spectre_SpectralDagger_Slow::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMoveSlowPct = pKV->GetInt("move_slow_pct", 0);
    m_nAttackSlow = pKV->GetInt("attack_slow", 0);
}

// src: RTTI CDAC_Modifier_Enchantress_3star (CDAC_Modifier vtable slot 69, +0x228); str "slow", "chance".
class CDAC_Modifier_Enchantress_3star : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nSlow;   // +0x840 ("slow")
    int32_t m_nChance; // +0x844 ("chance")
};
static_assert(offsetof(CDAC_Modifier_Enchantress_3star, m_nChance) == 0x844, "m_nChance");

// ---- server.dll:0x30d6b0 (80 B) ----
void CDAC_Modifier_Enchantress_3star::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nSlow = pKV->GetInt("slow", 0);
    m_nChance = pKV->GetInt("chance", 0);
}

// src: RTTI CDAC_Modifier_Kunkka_Tidebringer (CDAC_Modifier vtable slot 69, +0x228); str "damage_bonus", "cleave_pct".
class CDAC_Modifier_Kunkka_Tidebringer : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nDamageBonus; // +0x840 ("damage_bonus")
    int32_t m_nCleavePct;   // +0x844 ("cleave_pct")
};
static_assert(offsetof(CDAC_Modifier_Kunkka_Tidebringer, m_nCleavePct) == 0x844, "m_nCleavePct");

// ---- server.dll:0x30f3f0 (80 B) ----
void CDAC_Modifier_Kunkka_Tidebringer::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nDamageBonus = pKV->GetInt("damage_bonus", 0);
    m_nCleavePct = pKV->GetInt("cleave_pct", 0);
}

// src: RTTI CDAC_Modifier_CriticalStrike (CDAC_Modifier vtable slot 69, +0x228); str "crit_chance", "crit_bonus".
class CDAC_Modifier_CriticalStrike : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nCritChance; // +0x840 ("crit_chance")
    int32_t m_nCritBonus;  // +0x844 ("crit_bonus")
};
static_assert(offsetof(CDAC_Modifier_CriticalStrike, m_nCritBonus) == 0x844, "m_nCritBonus");

// ---- server.dll:0x310b10 (80 B) ----
void CDAC_Modifier_CriticalStrike::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nCritChance = pKV->GetInt("crit_chance", 0);
    m_nCritBonus = pKV->GetInt("crit_bonus", 0);
}

// src: RTTI CDAC_Modifier_WildAlliance_Inspire_Buff (CDAC_Modifier vtable slot 69, +0x228); str "armor", "hp_regen".
class CDAC_Modifier_WildAlliance_Inspire_Buff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nArmor;   // +0x840 ("armor")
    int32_t m_nHpRegen; // +0x844 ("hp_regen")
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Inspire_Buff, m_nHpRegen) == 0x844, "m_nHpRegen");

// ---- server.dll:0x312be0 (80 B) ----
void CDAC_Modifier_WildAlliance_Inspire_Buff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nArmor = pKV->GetInt("armor", 0);
    m_nHpRegen = pKV->GetInt("hp_regen", 0);
}

// src: RTTI CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow (CDAC_Modifier vtable slot 69, +0x228); str "movement_speed", "attack_speed".
class CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMovementSpeed; // +0x840 ("movement_speed")
    int32_t m_nAttackSpeed;   // +0x844 ("attack_speed")
};
static_assert(offsetof(CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow, m_nAttackSpeed) == 0x844, "m_nAttackSpeed");

// ---- server.dll:0x3475f0 (80 B) ----
void CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMovementSpeed = pKV->GetInt("movement_speed", 0);
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
}
