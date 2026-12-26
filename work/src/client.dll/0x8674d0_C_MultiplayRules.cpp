// src: RTTI (.?AVC_MultiplayRules@@ in client.dll:0x8674d0, 0x867540, 0x867560, 0x867580)
// Reconstructed C_MultiplayRules damage type methods (vtable slots 33, 27, 28, 29; Source SDK multiplay_gamerules.cpp).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_multiplay_rules.h"

// Source SDK shareddefs.h damage bits
enum : int {
    DMG_CRUSH = 1 << 0,
    DMG_BURN = 1 << 3,
    DMG_FALL = 1 << 5,
    DMG_PREVENT_PHYSICS_FORCE = 1 << 11,
    DMG_DROWN = 1 << 14,
    DMG_PHYSGUN = 1 << 23,
    DMG_PLASMA = 1 << 24,
};

int C_MultiplayRules::Damage_GetNoPhysicsForce() {
    int iTimeBasedDamage = Damage_GetTimeBased();
    return DMG_FALL | DMG_BURN | DMG_PLASMA | DMG_DROWN | iTimeBasedDamage | DMG_CRUSH | DMG_PHYSGUN | DMG_PREVENT_PHYSICS_FORCE;
}

bool C_MultiplayRules::Damage_ShowOnHUD(int iDmgType) {
    return (iDmgType & Damage_GetShowOnHud()) != 0;
}

bool C_MultiplayRules::Damage_NoPhysicsForce(int iDmgType) {
    return (iDmgType & Damage_GetNoPhysicsForce()) != 0;
}

bool C_MultiplayRules::Damage_ShouldNotBleed(int iDmgType) {
    return (iDmgType & Damage_GetShouldNotBleed()) != 0;
}
