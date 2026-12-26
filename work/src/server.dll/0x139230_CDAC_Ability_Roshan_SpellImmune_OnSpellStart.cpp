// src: RTTI CDAC_Ability_Roshan_SpellImmune, server.dll vtable slot 245; str "modifier_black_king_bar_immune_old", "duration"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Roshan_SpellImmune : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecDuration; // +0x538 src: ability key "duration" (0x139100_CDAC_Ability_Roshan_SpellImmune.cpp)
};
static_assert(offsetof(CDAC_Ability_Roshan_SpellImmune, m_vecDuration) == 0x538, "m_vecDuration");

// server.dll:0x139230 (814 B)
void CDAC_Ability_Roshan_SpellImmune::OnSpellStart()
{
    KeyValues kv("modifier_black_king_bar_immune_old");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_black_king_bar_immune_old", &kv, false);
    DAC_Purge(GetAbilityCaster(this), this, DAC_PURGE_DEBUFFS);
}
