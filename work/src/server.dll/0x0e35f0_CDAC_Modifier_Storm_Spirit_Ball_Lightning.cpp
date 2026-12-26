// src: RTTI CDAC_Modifier_Storm_Spirit_Ball_Lightning (CDAC_Modifier vtable slot 21, +0xa8; the same body is
//      slot 21 of CDAC_Modifier_Morphling_Waveform), RTTI CBaseEntity / CDAC_Ability (dynamic_cast),
//      schema CDAC_Ability_Storm_Spirit_Ball_Lightning (m_nProjectileID +0x538, m_vProjectileLocation +0x53c).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Ability_Storm_Spirit_Ball_Lightning (schema server.dll.json: base CDAC_Ability, sizeof 0x5d0) ----
class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    int32_t m_nProjectileID;       // +0x538
    Vector m_vProjectileLocation;  // +0x53c
};
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_vProjectileLocation) == 0x53c, "m_vProjectileLocation");

// ---- CDAC_Modifier_Storm_Spirit_Ball_Lightning (server.dll:0x0e35f0, 227 B) ----
class CDAC_Modifier_Storm_Spirit_Ball_Lightning : public CDAC_Modifier {
public:
    bool FUN_0e35f0(); // vtable slot 21 (+0xa8)
};

// Keeps the parent unit on the ball's projectile.
bool CDAC_Modifier_Storm_Spirit_Ball_Lightning::FUN_0e35f0()
{
    CDAC_Ability_Storm_Spirit_Ball_Lightning* pAbility = static_cast<CDAC_Ability_Storm_Spirit_Ball_Lightning*>(GetModifierAbility(this));
    CDAC_NPC* pParent = GetModifierParent(this);
    FUN_759bd0(pParent->m_pGameSceneNode, &pAbility->m_vProjectileLocation);
    return true;
}
