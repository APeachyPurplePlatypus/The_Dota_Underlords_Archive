// src: RTTI .?AVCBaseCombatWeapon@@ slot 272; public Source SDK basecombatweapon_shared.cpp DefaultTouch.
#include "source2/server_combat_weapon.h"

#define FL_DISSOLVING (1 << 28)        // public Source SDK const.h
#define SF_WEAPON_NO_PLAYER_PICKUP (1 << 1) // public Source SDK basecombatweapon_shared.h

// src: public Source SDK baseentity.h; m_fFlags is server.dll +0x288
inline bool IsDissolving(const CBaseEntity* pEntity) { return (pEntity->m_fFlags & FL_DISSOLVING) != 0; }
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

bool UTIL_ItemCanBeTouchedByPlayer(CBaseEntity* pItem, CBasePlayer* pPlayer); // src: server.dll:0x8734e0; public Source SDK item_world.cpp

// server.dll:0x7c8230 (205 B)
void CBaseCombatWeapon::DefaultTouch(CBaseEntity* pOther) {
    // Can't pick up dissolving weapons
    if (IsDissolving(this))
        return;

    // if it's not a player, ignore
    CBasePlayer* pPlayer = ToBasePlayer(pOther);
    if (!pPlayer)
        return;

    if (UTIL_ItemCanBeTouchedByPlayer(this, pPlayer)) {
        // This makes sure the player could potentially take the object
        // before firing the cache interaction output. That doesn't mean
        // the player WILL end up taking the object, but cache interactions
        // are fired as soon as you prove you have found the object, not
        // when you finally acquire it.
        m_OnCacheInteraction.FireOutput(pOther, this);
    }

    if (HasSpawnFlags(this, SF_WEAPON_NO_PLAYER_PICKUP))
        return;

    if (pPlayer->BumpWeapon(this))
        OnPickedUp(pPlayer);
}
