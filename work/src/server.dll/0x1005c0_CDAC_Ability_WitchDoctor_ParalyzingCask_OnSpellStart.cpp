// src: RTTI CDAC_Ability_WitchDoctor_ParalyzingCask, server.dll vtable slot 245; strings: the modifier, key, sound and particle names below
#include "include/dac_modifier_events.h"
#include "include/dac_unit_origin.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_WitchDoctor_ParalyzingCask : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // lists named after the modifier key that each one fills
    CUtlVector<int32_t> m_vecCaskBounces; // +0x538 one entry per cask thrown, starts at 0 guess: name
    int32_t m_nNextCaskID;                // +0x550 "caskID"
    CUtlVector<int32_t> m_vecUnk558; // +0x558 not read here
    CUtlVector<int32_t> m_vecUnk570; // +0x570 not read here
    CUtlVector<int32_t> m_vecUnk588; // +0x588 not read here
    CUtlVector<int32_t> m_vecSpeed; // +0x5a0 "speed"
};
static_assert(offsetof(CDAC_Ability_WitchDoctor_ParalyzingCask, m_vecSpeed) == 0x5a0, "m_vecSpeed");

// server.dll:0x1005c0 (1,545 B)
void CDAC_Ability_WitchDoctor_ParalyzingCask::OnSpellStart()
{
    m_vecCaskBounces.AddToTail(0);
    KeyValues kv("modifier_witchdoctor_cask");
    kv.SetPtr("target", ToDACNPC(EntityFromHandle(m_hCastTarget)));
    kv.SetFloat("delay", 0.0f);
    kv.SetInt("speed", GetLevelSpecialValue(m_vecSpeed, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", UnitOrigin(GetAbilityCaster(this)).x, UnitOrigin(GetAbilityCaster(this)).y,
                                           UnitOrigin(GetAbilityCaster(this)).z));
    kv.SetInt("caskID", m_nNextCaskID);
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_witchdoctor_cask", &kv, false);
    m_nNextCaskID++;
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_WitchDoctor.Paralyzing_Cask_Cast", nullptr, false);
}
