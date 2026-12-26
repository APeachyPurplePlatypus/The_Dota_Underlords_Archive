// src: RTTI .?AVCBasePlayer@@ slot 326; Source SDK game/server/player.cpp CBasePlayer::Weapon_Switch.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_viewmodel.h"

enum { EF_NODRAW = 0x020 }; // public Source SDK const.h

void PlayerResetAutoaim(CBasePlayer* pPlayer); // src: server.dll:0x8f02b0 (Source SDK CBasePlayer::ResetAutoaim)

inline CBaseViewModel* PlayerViewModel(const CBasePlayer* pPlayer, int nIndex) {
    return static_cast<CBaseViewModel*>(EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hViewModel[nIndex]));
}

// server.dll:0x7ebfe0 (440 B)
bool CBasePlayer::Weapon_Switch(CBaseCombatWeapon* pWeapon, int nViewModelIndex) {
    CBaseCombatWeapon* pLastWeapon = GetActiveWeapon();

    if (CBaseCombatCharacter::Weapon_Switch(pWeapon, nViewModelIndex)) {
        if (pLastWeapon && Weapon_ShouldSetLast(pLastWeapon, GetActiveWeapon()))
            Weapon_SetLast(pLastWeapon->GetLastWeapon());

        CBaseViewModel* pViewModel = PlayerViewModel(this, nViewModelIndex);
        if (pViewModel)
            pViewModel->RemoveEffects(EF_NODRAW);
        PlayerResetAutoaim(this);
        return true;
    }
    return false;
}
