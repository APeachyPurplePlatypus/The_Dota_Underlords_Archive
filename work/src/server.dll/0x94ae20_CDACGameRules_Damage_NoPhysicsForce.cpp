// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::Damage_NoPhysicsForce; RTTI CDACGameRules vtable slot 25.
#define GAME_DLL
#include "source2/server_dac_gamerules_w20.h"
#include "source2/takedamageinfo.h"

// Damage types that don't have to supply a physics force & position.
bool CDACGameRules::Damage_NoPhysicsForce(int iDmgType) {
    int iTimeBasedDamage = Damage_GetTimeBased();
    return ((iDmgType & (DMG_FALL | DMG_BURN | DMG_PLASMA | DMG_DROWN | iTimeBasedDamage | DMG_CRUSH | DMG_PHYSGUN | DMG_PREVENT_PHYSICS_FORCE)) != 0);
}
