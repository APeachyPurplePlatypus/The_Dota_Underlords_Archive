// src: RTTI .?AVCBasePlayer@@ slot 488; the second half of CBasePlayer::SelectItem in the Source SDK game/server/player.cpp.
#include "source2/server_entity_handle_lookup.h"

void PlayerResetAutoaim(CBasePlayer* pPlayer); // src: server.dll:0x8f02b0 (Source SDK CBasePlayer::ResetAutoaim)

// server.dll:0x7ec3e0 (207 B)
void CBasePlayer::SelectWeapon(CBaseCombatWeapon* pWeapon) {
    if (GetObserverMode() != 0)
        return;

    if (!Weapon_ShouldSelectItem(pWeapon))
        return;

    // Make sure the current weapon can be holstered
    CBaseCombatWeapon* pActiveWeapon = GetActiveWeapon();
    if (pActiveWeapon) {
        if (!pActiveWeapon->CanHolster())
            return;
        PlayerResetAutoaim(this);
    }

    static_cast<CBaseCombatCharacter*>(this)->Weapon_Switch(pWeapon, 0);
}
