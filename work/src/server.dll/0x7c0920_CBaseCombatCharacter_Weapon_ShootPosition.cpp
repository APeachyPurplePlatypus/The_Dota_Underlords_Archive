// src: public Source SDK game/shared/basecombatcharacter_shared.cpp CBaseCombatCharacter::Weapon_ShootPosition.
#include "source2/server_entities.h"
#include "source2/server_fog.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0x7c0920 (395 B)
Vector CBaseCombatCharacter::Weapon_ShootPosition(int nArg1, int nArg2, int nHand, int nMuzzle) {
    (void)nArg1;
    (void)nArg2;
    (void)nHand;
    (void)nMuzzle;
    Vector forward, right, up;

    AngleVectors(m_pGameSceneNode->GetAbsAngles(), &forward, &right, &up);

    Vector vecSrc = m_pGameSceneNode->GetAbsOrigin() + forward * m_HackedGunPos.y + right * m_HackedGunPos.x + up * m_HackedGunPos.z;

    return vecSrc;
}
