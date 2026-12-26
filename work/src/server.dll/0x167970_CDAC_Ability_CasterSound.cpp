// src: RTTI CDAC_Ability_GrannyLizard_ShotgunBlast, CDAC_Ogre_Magi_Bloodlust (CDAC_Ability vtable slot 243, +0x798);
//      str "Hero_Snapfire.Shotgun.Load", "Hero_OgreMagi.Bloodlust.Cast".
// Ability hooks that only play a sound on the caster through CDACGameRules (FUN_1b4380).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Ability_GrannyLizard_ShotgunBlast (server.dll:0x167970, 162 B) ----
class CDAC_Ability_GrannyLizard_ShotgunBlast : public CDAC_Ability {
public:
    void FUN_167970(); // vtable slot 243 (+0x798)
};

void CDAC_Ability_GrannyLizard_ShotgunBlast::FUN_167970()
{
    DACGameRules()->FUN_1b4380(GetAbilityCaster(this), true, "Hero_Snapfire.Shotgun.Load", nullptr, false);
}

// ---- CDAC_Ogre_Magi_Bloodlust (server.dll:0x108190, 162 B; also in the CDAC_Thunder_Lizard_Bloodlust vtable) ----
class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability {
public:
    void FUN_108190(); // vtable slot 243 (+0x798)
};

void CDAC_Ogre_Magi_Bloodlust::FUN_108190()
{
    DACGameRules()->FUN_1b4380(GetAbilityCaster(this), true, "Hero_OgreMagi.Bloodlust.Cast", nullptr, false);
}
