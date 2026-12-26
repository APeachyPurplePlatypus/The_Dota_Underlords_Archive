// src: RTTI CDAC_Ability_Enno_PoisonSpin, server.dll vtable slot 245; str "modifier_enno_poison_cast", "nNumTargets", "nRange",
//      "<NoAbilityName>", "Underlord_Enno.Poison_Spin"
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "include/dac_unit_speech.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Enno_PoisonSpin : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecNumTargets; // +0x538 "nNumTargets"
    CUtlVector<int32_t> m_vecRange;      // +0x550 "nRange"
};
static_assert(offsetof(CDAC_Ability_Enno_PoisonSpin, m_vecRange) == 0x550, "m_vecRange");

// server.dll:0x381470 (1,081 B)
void CDAC_Ability_Enno_PoisonSpin::OnSpellStart()
{
    int nNumTargets = GetLevelSpecialValue(m_vecNumTargets, m_iLevel);
    int nRange = GetLevelSpecialValue(m_vecRange, m_iLevel);
    KeyValues kv("modifier_enno_poison_cast");
    kv.SetInt("nNumTargets", nNumTargets);
    kv.SetInt("nRange", nRange);
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_enno_poison_cast", &kv, false);
    FUN_332ed0(&g_UnitSpeech, GetAbilityCaster(this), nullptr, GetAbilityName(this));
    RecordSoundEvent(GetAbilityCaster(this), "Underlord_Enno.Poison_Spin");
}
