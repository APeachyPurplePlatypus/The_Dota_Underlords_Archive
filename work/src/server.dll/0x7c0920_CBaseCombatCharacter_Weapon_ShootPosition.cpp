// src: public Source SDK game/shared/basecombatcharacter_shared.cpp CBaseCombatCharacter::Weapon_ShootPosition.
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: server.dll:0xb88db0

// server.dll:0x7c0920 (395 B)
Vector CBaseCombatCharacter::Weapon_ShootPosition() {
    Vector forward, right, up;

    AngleVectors(m_pGameSceneNode->GetAbsAngles(), &forward, &right, &up);

    Vector vecSrc = m_pGameSceneNode->GetAbsOrigin() + forward * m_HackedGunPos.y + right * m_HackedGunPos.x + up * m_HackedGunPos.z;

    return vecSrc;
}
