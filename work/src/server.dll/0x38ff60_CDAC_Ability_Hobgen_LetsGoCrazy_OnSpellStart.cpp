// src: RTTI CDAC_Ability_Hobgen_LetsGoCrazy, server.dll vtable slot 245; list names from 0x0d2670_CDAC_Ability_Spawn.cpp
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "include/dac_unit_speech.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Hobgen_LetsGoCrazy : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x538 "bonus_aspd"
    CUtlVector<int32_t> m_vecModelScale; // +0x550 "model_scale", per rank of the unit
};
static_assert(offsetof(CDAC_Ability_Hobgen_LetsGoCrazy, m_vecModelScale) == 0x550, "m_vecModelScale");

// server.dll:0x38ff60 (1,897 B)
void CDAC_Ability_Hobgen_LetsGoCrazy::OnSpellStart()
{
    if (CDAC_Modifier* pCast = GetOwnerUnit(this)->m_pModifierManager->FindModifierByName("modifier_hobgen_letsgocrazy_cast", GetOwnerUnit(this)))
        FUN_2a2d00(pCast, 0);
    KeyValues kv("modifier_hobgen_letsgocrazy");
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_hobgen_letsgocrazy", &kv, false);
    KeyValues kvAura("modifier_hobgen_letsgocrazy_aura");
    kvAura.SetInt("bonus_aspd", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
    kvAura.SetInt("model_scale", GetLevelSpecialValue(m_vecModelScale, m_iLevel) * GetAbilityCaster(this)->m_nRank);
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_hobgen_letsgocrazy_aura", &kvAura, false);
    FUN_332ed0(&g_UnitSpeech, GetAbilityCaster(this), nullptr, GetAbilityName(this));
    RecordSoundEvent(GetAbilityCaster(this), "Underlord_Hobgen.LetsGoCrazy");
}
