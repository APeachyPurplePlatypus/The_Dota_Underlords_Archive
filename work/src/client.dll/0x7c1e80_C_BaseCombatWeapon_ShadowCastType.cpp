// src: public SDK game/shared/basecombatweapon_shared.cpp and game/client/c_basecombatweapon.cpp; RTTI .?AVC_BaseCombatWeapon@@,
//      vtable client.dll:0xe66738 slot 98
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

enum { WEAPON_IS_CARRIED_BY_PLAYER = 1 }; // src: public SDK shareddefs.h
enum { SHADOWS_NONE = 0, SHADOWS_SIMPLE = 1 }; // src: public SDK engine/ivmodelrender.h ShadowType_t
enum { EF_NOSHADOW = 0x10, EF_NODRAW = 0x20 }; // src: public SDK const.h

static inline C_BaseEntity* GetOwnerEntityOf(const C_BaseCombatWeapon* pWeapon) {
    return GameEntityFromHandle(pWeapon->m_hOwner);
}

// client.dll:0x7c1e80 (183 B)
uint32_t C_BaseCombatWeapon::ShadowCastType() {
    if (IsEffectActive(EF_NOSHADOW))
        return SHADOWS_NONE;
    if (!GetOwnerEntityOf(this))
        return SHADOWS_SIMPLE;
    if (ShouldDrawBase())
        return SHADOWS_NONE;
    return m_iState != WEAPON_IS_CARRIED_BY_PLAYER;
}
