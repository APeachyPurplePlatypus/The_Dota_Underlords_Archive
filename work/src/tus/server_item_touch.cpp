// src: public Source SDK game/server/item_world.cpp CItem::ItemTouch.
#include "source2/server_item_generic.h"

extern int gEvilImpulse101; // src: server.dll:0x126e698; public Source SDK player.cpp
bool UTIL_ItemCanBeTouchedByPlayer(CBaseEntity* pItem, CBasePlayer* pPlayer); // src: server.dll:0x8734e0; public Source SDK item_world.cpp

// server.dll:0x873850 (327 B)
void CItem::ItemTouch(CBaseEntity* pOther) {
    // Vehicles can touch items + pick them up
    if (pOther->GetServerVehicle()) {
        pOther = pOther->GetServerVehicle()->GetPassenger(0);
        if (!pOther)
            return;
    }

    // if it's not a player, ignore
    if (!pOther->IsPlayer())
        return;

    CBasePlayer* pPlayer = static_cast<CBasePlayer*>(pOther);

    // Must be a valid pickup scenario (no blocking).
    if (!UTIL_ItemCanBeTouchedByPlayer(this, pPlayer))
        return;

    m_OnCacheInteraction.FireOutput(pOther, this);

    // Can I even pick stuff up?
    if (pPlayer->m_bPreventWeaponPickup)
        return;

    // ok, a player is touching this item, but can he have it?
    if (!g_pGameRules->CanHaveItem(pPlayer, this))
        return;

    if (MyTouch(pPlayer)) {
        OnPickedUp(pOther, pPlayer);
    } else if (gEvilImpulse101) {
        Server_ItemRemoveEntity(g_pItemGenericRemoveMgr, this);
    }
}
