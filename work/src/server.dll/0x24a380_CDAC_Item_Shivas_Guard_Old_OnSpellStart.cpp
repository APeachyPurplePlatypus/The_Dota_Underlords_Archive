// src: RTTI CDAC_Item_Shivas_Guard_Old, server.dll vtable slot 245; str "modifier_shivas_guard_old_blast", "blast_speed",
//      "blast_radius", "blast_damage", "blast_debuff_move_speed", "blast_debuff_attack_speed", "blast_debuff_duration",
//      "DOTA_Item.Shivas.Activate"
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_item_dtors.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Item_Shivas_Guard_Old : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVectorRaw m_vecUnk578;                     // +0x578 not read here
    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecBlastSpeed;             // +0x590 "blast_speed"
    CUtlVector<int32_t> m_vecBlastRadius;            // +0x5a8 "blast_radius"
    CUtlVector<int32_t> m_vecBlastDamage;            // +0x5c0 "blast_damage"
    CUtlVector<int32_t> m_vecBlastDebuffMoveSpeed;   // +0x5d8 "blast_debuff_move_speed"
    CUtlVector<int32_t> m_vecBlastDebuffAttackSpeed; // +0x5f0 "blast_debuff_attack_speed"
    CUtlVector<float> m_vecBlastDebuffDuration;      // +0x608 "blast_debuff_duration"
};
static_assert(offsetof(CDAC_Item_Shivas_Guard_Old, m_vecBlastDebuffDuration) == 0x608, "m_vecBlastDebuffDuration");

// server.dll:0x24a380 (1,216 B)
void CDAC_Item_Shivas_Guard_Old::OnSpellStart()
{
    KeyValues kv("modifier_shivas_guard_old_blast");
    kv.AddInt("blast_speed", GetLevelSpecialValue(m_vecBlastSpeed, m_iLevel));
    kv.AddInt("blast_radius", GetLevelSpecialValue(m_vecBlastRadius, m_iLevel));
    kv.AddInt("blast_damage", GetLevelSpecialValue(m_vecBlastDamage, m_iLevel));
    kv.AddInt("blast_debuff_move_speed", GetLevelSpecialValue(m_vecBlastDebuffMoveSpeed, m_iLevel));
    kv.AddInt("blast_debuff_attack_speed", GetLevelSpecialValue(m_vecBlastDebuffAttackSpeed, m_iLevel));
    kv.AddFloat("blast_debuff_duration", GetLevelSpecialValue(m_vecBlastDebuffDuration, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_shivas_guard_old_blast", &kv, false);
    RecordSoundEvent(GetAbilityCaster(this), "DOTA_Item.Shivas.Activate");
}
