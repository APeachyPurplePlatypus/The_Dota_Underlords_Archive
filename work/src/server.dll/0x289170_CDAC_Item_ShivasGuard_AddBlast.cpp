// src: called by CDAC_Item_ShivasGuard slot 245 (0x289130); str "modifier_shivas_guard_blast"; list names from
//      0x0d2670_CDAC_Ability_Spawn.cpp
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_item_dtors.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

// Position of a level list in CDAC_Item_ShivasGuard::m_vecSpecial (+0x578, 0x18 bytes each), in the order in which Spawn loads them
enum ShivasGuardSpecial_t {
    SHIVAS_BonusArmor,
    SHIVAS_BlastSpeed,
    SHIVAS_BlastRadius,
    SHIVAS_BlastDamage,
    SHIVAS_BlastDebuffMoveSpeed,
    SHIVAS_BlastDebuffAttackSpeed,
    SHIVAS_BlastDebuffDuration,
    SHIVAS_OffensiveBonusDamage,
    SHIVAS_DefensiveDebuffDuration,
};

template <class T>
inline T GetShivasValue(const CDAC_Item_ShivasGuard* pItem, ShivasGuardSpecial_t nSpecial)
{
    return GetLevelSpecialValue(reinterpret_cast<const CUtlVector<T>&>(pItem->m_vecSpecial[nSpecial]), pItem->m_iLevel);
}

// server.dll:0x289170 (1,144 B)
// guess: name and free-function form (a member in the shipped source)
void DAC_ShivasGuardAddBlast(CDAC_Item_ShivasGuard* pItem)
{
    KeyValues kv("modifier_shivas_guard_blast");
    int nDebuffDuration = pItem->HasDefensiveGem() ? GetShivasValue<float>(pItem, SHIVAS_DefensiveDebuffDuration)
                                            : GetShivasValue<float>(pItem, SHIVAS_BlastDebuffDuration);
    kv.AddInt("blast_speed", GetShivasValue<int32_t>(pItem, SHIVAS_BlastSpeed));
    kv.AddInt("blast_radius", GetShivasValue<int32_t>(pItem, SHIVAS_BlastRadius));
    kv.AddInt("blast_damage", pItem->HasOffensiveGem() ? GetShivasValue<int32_t>(pItem, SHIVAS_OffensiveBonusDamage) + GetShivasValue<int32_t>(pItem, SHIVAS_BlastDamage)
                                                : GetShivasValue<int32_t>(pItem, SHIVAS_BlastDamage));
    kv.AddInt("blast_debuff_move_speed", GetShivasValue<int32_t>(pItem, SHIVAS_BlastDebuffMoveSpeed));
    kv.AddInt("blast_debuff_attack_speed", GetShivasValue<int32_t>(pItem, SHIVAS_BlastDebuffAttackSpeed));
    kv.AddFloat("blast_debuff_duration", nDebuffDuration);
    GetOwnerUnit(pItem)->AddNewModifier(GetOwnerUnit(pItem), pItem, "modifier_shivas_guard_blast", &kv, false);
}
