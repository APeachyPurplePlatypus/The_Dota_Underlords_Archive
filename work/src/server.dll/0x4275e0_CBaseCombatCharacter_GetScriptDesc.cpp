// src: str "BaseCombatCharacter" / "CBaseCombatCharacter" (server.dll:0x4275e0)
// VScript class description for CBaseCombatCharacter (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_entities.h"

BEGIN_SCRIPTDESC(CBaseCombatCharacter, CBaseFlex, "BaseCombatCharacter")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptWeapon_ShootPosition, "ShootPosition", "Returns the shoot position eyes (or hand in VR).", "nHand\0nMuzzle")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetEquippedWeapons, "GetEquippedWeapons", "GetEquippedWeapons() : Returns an array of all the equipped weapons")
    DEFINE_SCRIPTFUNC_NAMED(WeaponCount, "GetWeaponCount", "GetWeaponCount() : Gets the number of weapons currently equipped")
    DEFINE_SCRIPTFUNC(GetFaction, "Get the combat character faction.")
END_SCRIPTDESC()
