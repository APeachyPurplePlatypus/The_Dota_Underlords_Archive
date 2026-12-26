// src: RTTI CDAC_Ability_Hobgen_LetsGoCrazy, server.dll vtable slot 243; str "modifier_hobgen_letsgocrazy_cast",
//      "Underlord_Hobgen.LetsGoCrazy.Crate"
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/tier1/keyvalues.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Hobgen_LetsGoCrazy : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;
};

// server.dll:0x38fb50 (753 B)
void CDAC_Ability_Hobgen_LetsGoCrazy::OnAbilityPhaseStart()
{
    KeyValues kv("modifier_hobgen_letsgocrazy_cast");
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_hobgen_letsgocrazy_cast", &kv, false);
    RecordSoundEvent(GetAbilityCaster(this), "Underlord_Hobgen.LetsGoCrazy.Crate");
}
