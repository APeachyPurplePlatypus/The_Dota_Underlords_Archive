// src: RTTI CDACPlayer slot 7
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_iHideHUD)

void CollisionProp_SetSolid(CCollisionProperty* pProp, int8_t nSolid); // server.dll:0x8056a0

enum { MOVETYPE_FLY = 4 };
enum { SOLID_NONE = 0 };
enum { HIDEHUD_ALL = 1 << 2 };

// server.dll:0x2eeeb0 (313 B)
void CDACPlayer::Spawn(const CEntityKeyValues* pKeyValues) {
    CollisionProp_UpdateCollision(&m_Collision);
    CBaseCombatCharacter::Spawn(pKeyValues);
    OnPlayerStateReset(pKeyValues);
    m_bSaveLoad = false;
    EntitySetMoveType(this, MOVETYPE_FLY, 0);
    CollisionProp_SetSolid(&m_Collision, SOLID_NONE);
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_iHideHUD>(m_Local.m_iHideHUD, m_Local.m_iHideHUD | HIDEHUD_ALL);
}
