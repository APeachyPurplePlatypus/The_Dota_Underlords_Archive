// src: RTTI .?AVC_BaseCombatWeapon@@ (client.dll) slots 7, 17, 35; public Source SDK game/shared/basecombatweapon_shared.cpp
#include "include/w193_entity_lookup.h"

enum {
    WEAPON_NOCLIP = -1,                      // public SDK basecombatweapon_shared.h
    EFL_USE_PARTITION_WHEN_NOT_SOLID = 1 << 18, // public SDK shareddefs.h
    FSOLID_USE_TRIGGER_BOUNDS = 1 << 1       // public SDK name; guess: the value in this engine
};

// src: public Source SDK basecombatweapon_shared.cpp GetOwner; slot 154 is the client's combat character cast
inline C_BaseEntity* WeaponOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseEntity*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

// The networked-variable assignment: stores only when the value changes.
inline void SetNetworked(int32_t& nVar, const int32_t& nValue) {
    if (nVar != nValue)
        nVar = nValue;
}

inline void C_BaseCombatWeapon::GiveDefaultAmmo() {
    if (UsesClipsForAmmo1()) {
        SetNetworked(m_iClip1, GetDefaultClip1());
    } else {
        m_iPrimaryAmmoCount = GetDefaultClip1();
        SetNetworked(m_iClip1, WEAPON_NOCLIP);
    }
    if (UsesClipsForAmmo2()) {
        SetNetworked(m_iClip2, GetDefaultClip2());
    } else {
        m_iSecondaryAmmoCount = GetDefaultClip2();
        SetNetworked(m_iClip2, WEAPON_NOCLIP);
    }
}

// client.dll:0x7a7e20 (298 B)
void C_BaseCombatWeapon::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    C_BaseAnimating::SpawnFromKeyValues(pKV);
    LoadWeaponData();

    m_iEFlags &= ~EFL_USE_PARTITION_WHEN_NOT_SOLID;
    if (GetCollisionProp())
        GetCollisionProp()->UpdatePartition();
    if (m_flFadeScale != 0.0f)
        m_flFadeScale = 0.0f;

    GiveDefaultAmmo();
    SetModel(GetWorldModel());

    // Bloat the box for player pickup
    CCollisionProperty* pCollision = CollisionProp();
    if (pCollision->m_triggerBloat != 36)
        pCollision->m_triggerBloat = 36;
    pCollision->AddSolidFlags(FSOLID_USE_TRIGGER_BOUNDS);
}

// client.dll:0x7a75a0 (233 B)
void C_BaseCombatWeapon::OnFirstReceived() {
    m_iEFlags &= ~EFL_USE_PARTITION_WHEN_NOT_SOLID;
    if (GetCollisionProp())
        GetCollisionProp()->UpdatePartition();
    if (m_flFadeScale != 0.0f)
        m_flFadeScale = 0.0f;
    GiveDefaultAmmo();
}

// client.dll:0x7c1a00 (185 B)
void C_BaseCombatWeapon::OnRestore() {
    C_BaseModelEntity::OnRestore();

    // If the local player is carrying the weapon, tell the hud it was just restored
    C_BasePlayer* pOwner = ToBasePlayer(WeaponOwner(this));
    if (pOwner && pOwner->m_bIsLocalPlayer)
        m_bJustRestored = true;
}
