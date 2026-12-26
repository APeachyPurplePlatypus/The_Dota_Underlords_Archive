// src: RTTI CDAC_Ability_Tinker_HeatSeekingMissile, CDAC_Ability_Sniper_Assassinate, CDAC_Ability_Puck_IllusoryOrb
// Per-level damage special scaled by the target's resistance (chained, 133 B each; same shape in all three classes).
// guess: the callee 0x2b2390 returns a resistance fraction; the method sits in a CDAC_Ability vtable slot not named in the shared header.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_abilities.h"

float DAC_GetDamageResist(CBaseEntity* pTarget); // src: server.dll:0x2b2390

class CDAC_Ability_Tinker_HeatSeekingMissile : public CDAC_Ability {
public:
    int32_t unk538[6];                                  // +0x538 (targets special)
    CDAC_AbilityLevelArray<int32_t> m_DamagePerMissile; // +0x550 src: str "damage_per_missile" (0xe9310)
    int32_t Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType); // src: FUN_0e9d20
};
static_assert(offsetof(CDAC_Ability_Tinker_HeatSeekingMissile, m_DamagePerMissile) == 0x550, "m_DamagePerMissile");

// src: FUN_0e9d20 (server.dll:0xe9d20, 133 B)
int32_t CDAC_Ability_Tinker_HeatSeekingMissile::Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType) {
    if (nDamageType == 2) {
        int32_t nDamage = m_DamagePerMissile.GetForLevel(m_iLevel);
        return (int32_t)((1.0f - DAC_GetDamageResist(pTarget)) * (float)nDamage);
    }
    return 0;
}

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    CDAC_AbilityLevelArray<int32_t> m_Damage; // +0x538 guess: damage special
    int32_t Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType); // src: FUN_0eb7a0
};
static_assert(offsetof(CDAC_Ability_Sniper_Assassinate, m_Damage) == 0x538, "m_Damage");

// src: FUN_0eb7a0 (server.dll:0xeb7a0, 133 B)
int32_t CDAC_Ability_Sniper_Assassinate::Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType) {
    if (nDamageType == 2) {
        int32_t nDamage = m_Damage.GetForLevel(m_iLevel);
        return (int32_t)((1.0f - DAC_GetDamageResist(pTarget)) * (float)nDamage);
    }
    return 0;
}

class CDAC_Ability_Puck_IllusoryOrb : public CDAC_Ability {
public:
    int32_t unk538[12];                       // +0x538
    CDAC_AbilityLevelArray<int32_t> m_Damage; // +0x568 guess: damage special
    int32_t Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType); // src: FUN_0eebe0
};
static_assert(offsetof(CDAC_Ability_Puck_IllusoryOrb, m_Damage) == 0x568, "m_Damage");

// src: FUN_0eebe0 (server.dll:0xeebe0, 133 B)
int32_t CDAC_Ability_Puck_IllusoryOrb::Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType) {
    if (nDamageType == 2) {
        int32_t nDamage = m_Damage.GetForLevel(m_iLevel);
        return (int32_t)((1.0f - DAC_GetDamageResist(pTarget)) * (float)nDamage);
    }
    return 0;
}
