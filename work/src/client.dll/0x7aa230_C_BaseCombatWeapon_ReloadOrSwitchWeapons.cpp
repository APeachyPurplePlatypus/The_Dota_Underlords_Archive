// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll, vtable 0xe66738 slot 298);
//      public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::ReloadOrSwitchWeapons;
//      schema (work/schemas/client.dll.json via work/include/source2/client_entities.h).
// Reconstructed Source 2 client C_BaseCombatWeapon::ReloadOrSwitchWeapons (client.dll:0x7aa230, 686 B).

#define CLIENT_DLL
#include "../../src/client.dll/include/w193_entity_lookup.h"
#include "../../include/source2/client_game_rules.h"

enum {
    ITEM_FLAG_NOAUTORELOAD = (1 << 1),
    ITEM_FLAG_NOAUTOSWITCHEMPTY = (1 << 2),
};

static inline C_BaseCombatCharacter* GetOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pEntity = GameEntityFromHandle(pWeapon->m_hOwner);
    return pEntity ? reinterpret_cast<C_BaseCombatCharacter*>(pEntity->IsVisiblePointTarget()) : nullptr;
}

static inline C_BaseCombatCharacter* ToBasePlayer(C_BaseCombatCharacter* pEntity) {
    if (!pEntity || !pEntity->IsPlayer()) {
        return nullptr;
    }
    return pEntity;
}

template <class T>
static inline void SetNetworked(T& member, const T& value) {
    if (member != value) {
        member = value;
    }
}

// client.dll:0x7aa230 (686 B, slot 298)
bool C_BaseCombatWeapon::ReloadOrSwitchWeapons() {
    C_BaseCombatCharacter* pOwner = ToBasePlayer(GetOwner(this));

    m_bFireOnEmpty = false;

    // If we don't have any ammo, switch to the next best weapon
    if (!HasAnyAmmo() && m_flNextPrimaryAttack < ReadClientCurTime() && m_flNextSecondaryAttack < ReadClientCurTime()) {
        // weapon isn't useable, switch.
        if (!(GetWeaponFlags() & ITEM_FLAG_NOAUTOSWITCHEMPTY) && g_pGameRules->SwitchToNextBestWeapon(pOwner, this)) {
            SetNetworked(m_flNextPrimaryAttack, static_cast<float>(ReadClientCurTime() + 0.3));
            return true;
        }
    } else {
        // Weapon is useable. Reload if empty and weapon has waited as long as it has to after firing
        if (UsesClipsForAmmo1() && m_iClip1 == 0 && !(GetWeaponFlags() & ITEM_FLAG_NOAUTORELOAD)) {
            if (m_flNextPrimaryAttack < ReadClientCurTime() && m_flNextSecondaryAttack < ReadClientCurTime()) {
                if (Reload()) {
                    return true;
                }
            }
        }
    }

    return false;
}
