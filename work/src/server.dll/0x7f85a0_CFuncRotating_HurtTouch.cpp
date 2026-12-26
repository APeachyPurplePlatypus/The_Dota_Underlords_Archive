// src: public Source SDK game/server/bmodels.cpp CFuncRotating::HurtTouch.
#include "source2/server_func_rotating.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_entity_take_damage.h"
#include "source2/takedamageinfo_inlines.h"

// server.dll:0x7f85a0 (507 B)
// Purpose: Touch - will hurt others based on how fast the brush is spinning
void CFuncRotating::HurtTouch(CBaseEntity* pOther) {
    // we can't hurt this thing, so we're not concerned with it
    if (!pOther->m_takedamage)
        return;

    // calculate damage based on rotation speed
    m_flBlockDamage = FastSqrt(GetLocalAngularVelocity().LengthSqr()) / 10;

    CTakeDamageInfo info(this, this, m_flBlockDamage, DMG_CRUSH);
    pOther->TakeDamage(info);

    Vector vecNewVelocity = pOther->m_pGameSceneNode->GetAbsOrigin() - WorldSpaceCenter();
    VectorNormalize(vecNewVelocity);
    vecNewVelocity *= m_flBlockDamage;
    pOther->SetAbsVelocity(vecNewVelocity);
}
