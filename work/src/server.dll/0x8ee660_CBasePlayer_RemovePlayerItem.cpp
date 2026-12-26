// src: RTTI .?AVCBasePlayer@@ slot 332; Source SDK game/server/player.cpp CBasePlayer::RemovePlayerItem.
#include "source2/server_entity_handle_lookup.h"

#define TICK_NEVER_THINK (-1) // public Source SDK

// The think context is a string token; an empty one is the entity's own think.
struct ThinkContextToken {
    ThinkContextToken() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
};
void Entity_SetNextThink(CBaseEntity* pSelf, float flThinkTime, ThinkContextToken context);                                      // src: server.dll:0x3a5ac0
void Entity_SetThink(CBaseEntity* pSelf, void (*pfnThink)(), float flNextThink, ThinkContextToken context, void* pExtra);        // src: server.dll:0x3a5850

void Player_ResetAutoaim(CBasePlayer* pSelf);                                               // src: server.dll:0x8f02b0 (Source SDK CBasePlayer::ResetAutoaim)
bool CombatCharacter_WeaponDetach(CBaseCombatCharacter* pSelf, CBaseCombatWeapon* pWeapon); // src: server.dll:0x7bd6d0 (Source SDK Weapon_Detach)

// server.dll:0x8ee660 (331 B)
bool CBasePlayer::RemovePlayerItem(CBaseCombatWeapon* pItem) {
    if (GetActiveWeapon() == pItem) {
        Player_ResetAutoaim(this);
        pItem->Holster(nullptr);
        Entity_SetNextThink(pItem, TICK_NEVER_THINK, ThinkContextToken()); // crowbar may be trying to swing again, etc
        Entity_SetThink(pItem, nullptr, 0.0f, ThinkContextToken(), nullptr);
    }
    if (EntitySystemInstance(EntitySystemHandle(m_hLastWeapon)) == pItem)
        Weapon_SetLast(nullptr);

    return CombatCharacter_WeaponDetach(this, pItem);
}
