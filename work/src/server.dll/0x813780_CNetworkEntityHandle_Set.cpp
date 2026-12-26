// src: Source SDK networkvar.h CNetworkHandleBase<Type, Changer>::Set(const Type*), one instance per networked entity handle.
//      Each instance names its member by the offset passed to NetworkStateChanged (schema CBasePlayer, CBaseCombatCharacter,
//      CEnvProjectedTexture, CSprite) and by the class of the caller.
// guess: the entity type is CBaseEntity where the schema gives only "CHandle".
#include "source2/network_entity_handle.h"
#include "source2/server_entities.h"
#include "source2/server_env_projected_texture.h"
#include "source2/server_sprite.h"

NETWORK_HANDLE_CHANGER(CBasePlayer, m_hUseEntity);
NETWORK_HANDLE_CHANGER(CBasePlayer, m_hZoomOwner);
NETWORK_HANDLE_CHANGER(CBasePlayer, m_hObserverTarget);
NETWORK_HANDLE_CHANGER(CBasePlayer, m_hVehicle);
NETWORK_HANDLE_CHANGER(CBasePlayer, m_hColorCorrectionCtrl);
NETWORK_HANDLE_CHANGER(CBasePlayer, m_hPostProcessCtrl);
NETWORK_HANDLE_CHANGER(CBaseCombatCharacter, m_hActiveWeapon);
NETWORK_HANDLE_CHANGER(CEnvProjectedTexture, m_hTargetEntity);
NETWORK_HANDLE_CHANGER(CSprite, m_hAttachedToEntity);

template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hUseEntity>;                  // server.dll:0x3802e0
template class CNetworkEntityHandle<CBaseCombatWeapon, CBaseCombatCharacter_NetworkVar_m_hActiveWeapon>; // server.dll:0x7e1e50
template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hZoomOwner>;                  // server.dll:0x813780
template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hObserverTarget>;             // server.dll:0x813860
template class CNetworkEntityHandle<CBaseEntity, CEnvProjectedTexture_NetworkVar_m_hTargetEntity>;      // server.dll:0x8263f0
template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hVehicle>;                    // server.dll:0x906720
template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hColorCorrectionCtrl>;        // server.dll:0x906800
template class CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hPostProcessCtrl>;            // server.dll:0x9068e0
template class CNetworkEntityHandle<CBaseEntity, CSprite_NetworkVar_m_hAttachedToEntity>;               // server.dll:0x98d630
