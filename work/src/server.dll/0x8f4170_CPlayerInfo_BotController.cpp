// CPlayerInfo's IBotController methods (vtable server.dll:0xe5e308, slots 1 to 9). Each one acts only on a bot.
// src: public Source SDK 2013 game/server/player.cpp; RTTI CPlayerInfo; schema m_pParent +0x10
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
// The player's virtual function in slot 548 is called IsHLTV in server_entities.h; the SDK calls IsBot here.
#include "source2/server_playerinfo.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0
extern QAngle vec3_angle;  // src: server.dll:0x12557b0

void CPlayerInfo::SetAbsOrigin(Vector& vec) {
    if (m_pParent->IsHLTV())
        m_pParent->m_pGameSceneNode->SetAbsOrigin(vec);
}

void CPlayerInfo::SetAbsAngles(QAngle& ang) {
    if (m_pParent->IsHLTV())
        m_pParent->m_pGameSceneNode->SetAbsAngles(ang);
}

void CPlayerInfo::RemoveAllItems(bool removeSuit) {
    if (m_pParent->IsHLTV())
        m_pParent->RemoveAllItems(removeSuit);
}

void CPlayerInfo::SetActiveWeapon(const char* WeaponName) {
    if (m_pParent->IsHLTV()) {
        CGameSceneNode* pNode = m_pParent->m_pGameSceneNode;
        CBaseCombatWeapon* pWeapon = static_cast<CBaseCombatWeapon*>(
            CBaseEntity::Create(WeaponName, pNode->m_vecOrigin.m_vecValue, pNode->m_angRotation, m_pParent));
        if (pWeapon) {
            m_pParent->Weapon_Equip(pWeapon);
            m_pParent->Weapon_Switch(pWeapon, 0);
        }
    }
}

void CPlayerInfo::SetLocalOrigin(const Vector& origin) {
    if (m_pParent->IsHLTV())
        m_pParent->m_pGameSceneNode->SetLocalOrigin(origin);
}

const Vector CPlayerInfo::GetLocalOrigin() {
    if (m_pParent->IsHLTV())
        return m_pParent->m_pGameSceneNode->m_vecOrigin.m_vecValue;
    return vec3_origin;
}

void CPlayerInfo::SetLocalAngles(const QAngle& angles) {
    if (m_pParent->IsHLTV())
        m_pParent->m_pGameSceneNode->SetLocalAngles(angles);
}

const QAngle CPlayerInfo::GetLocalAngles() {
    if (m_pParent->IsHLTV())
        return m_pParent->m_pGameSceneNode->m_angRotation;
    return vec3_angle;
}

bool CPlayerInfo::IsEFlagSet(int nEFlagMask) {
    if (m_pParent->IsHLTV())
        return (m_pParent->m_iEFlags & nEFlagMask) != 0;
    return false;
}
