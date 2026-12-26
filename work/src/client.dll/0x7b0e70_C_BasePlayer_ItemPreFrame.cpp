// src: RTTI .?AVC_BasePlayer@@ (client.dll vtable 0xe60fb0, slot 354); Source SDK 2013 baseplayer_shared.cpp
//   CBasePlayer::ItemPreFrame (0x7b0e70, 219 B), client form
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"

// client.dll:0x7b0e70 (219 B)
void C_BasePlayer::ItemPreFrame() {
    PlayerUse(false);
    C_BaseCombatWeapon* pActive = GetActiveWeapon();
    // Allow all the holstered weapons to update
    for (int i = 0; i < m_hMyWeapons.m_Size; ++i) {
        C_BaseCombatWeapon* pWeapon = GetWeapon(i);
        if (pWeapon == nullptr)
            continue;
        if (pActive == pWeapon)
            continue;
        pWeapon->ItemHolsterFrame();
    }
    if (ReadClientCurTime() < m_flNextAttack)
        return;
    if (!pActive)
        return;
    if (!pActive->IsPredicted())
        return;
    pActive->ItemPreFrame();
}
