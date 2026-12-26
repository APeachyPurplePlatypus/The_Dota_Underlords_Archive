// src: RTTI CDAC_Ability_Lich_FrostShield (base CDAC_Ability; vtable slot 245);
//      str "modifier_lich_frost_shield", "duration", "tick_interval", "damage_reduction", "radius",
//      "damage_per_second", "move_slow_pct", "attack_slow", "Hero_Lich.IceAge"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_ability_lich_frost_shield.h"

// The unit in m_hCastTarget. guess: name (inline accessor; the cast bodies look the handle up once per use).
// forceinline: expanded at every call site in shipped code (server.dll 0x306640 twice)
__forceinline CDAC_NPC* GetAbilityCastTarget(const CDAC_Ability* pAbility)
{
    return ToDACNPC(EntityFromHandle(pAbility->m_hCastTarget));
}

// server.dll:0x306640 (1131 B): shields the cast target (used unchecked, as shipped) and plays the sound on it.
void CDAC_Ability_Lich_FrostShield::OnSpellStart()
{
    KeyValues kv("modifier_lich_frost_shield");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetFloat("tick_interval", GetLevelSpecialValue(m_vecTickInterval, m_iLevel));
    kv.SetInt("damage_reduction", GetLevelSpecialValue(m_vecDamageResistPct, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("damage_per_second", GetLevelSpecialValue(m_vecDamagePerSecond, m_iLevel));
    kv.SetInt("move_slow_pct", GetLevelSpecialValue(m_vecMoveSlowPct, m_iLevel));
    kv.SetInt("attack_slow", GetLevelSpecialValue(m_vecAttackSlow, m_iLevel));
    GetAbilityCastTarget(this)->AddNewModifier(GetAbilityCaster(this), this, "modifier_lich_frost_shield", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCastTarget(this), true, "Hero_Lich.IceAge", nullptr, false);
}
