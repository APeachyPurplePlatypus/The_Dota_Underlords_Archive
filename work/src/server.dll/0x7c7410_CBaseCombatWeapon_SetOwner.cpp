// src: public Source SDK basecombatweapon_shared.cpp, CBaseCombatWeapon::SetOwner.
// src: guess - Server_WeaponSetOwner follows the declaration in CBaseCombatWeapon::Equip.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/network_entity_handle.h"
#include "source2/server_entity_effects.h"

NETWORK_HANDLE_CHANGER(CBaseCombatWeapon, m_hOwner);

void Server_WeaponSetOwner(CBaseCombatWeapon* pWeapon, CBaseCombatCharacter* pOwner) {
    using OwnerHandle = CNetworkEntityHandle<CBaseCombatCharacter, CBaseCombatWeapon_NetworkVar_m_hOwner>;
    reinterpret_cast<OwnerHandle&>(pWeapon->m_hOwner).Set(pOwner);
    DispatchUpdateTransmitState(pWeapon);
}
