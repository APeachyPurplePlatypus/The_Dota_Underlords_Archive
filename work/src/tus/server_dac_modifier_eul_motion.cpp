// The lifted unit circles around its place and turns.
// src: RTTI and vtable slot 93; server.dll:0x25e670

#include "source2/server_modifier_eul.h"
#include "source2/server_sprite_oriented.h"

// server.dll:0x25e670 (579 B)
void CDAC_Modifier_Eul_Debuff::UpdateHorizontalMotion(CBaseEntity* pParent, float dt) {
    // guess: names; the values are the constants of the shipped code
    const double k_flTwoPi = 6.283185307179586;
    const float k_flWideCircleSeconds = 1.5f;
    const float k_flSmallCircleSeconds = 0.7f;
    const float k_flWideCircleRadius = 30.0f;
    const float k_flSmallCircleRadius = 20.0f;
    const float k_flTurnSeconds = 0.45f;

    m_flElapsed += dt;
    float flDuration = GetDuration();
    // The shipped factors 0x3da3d70b and 0x3d23d70b are one bit above 0.08f and 0.04f: folded products with a common
    // factor, 0.2f * 0.4f and 0.2f * 0.2f. guess: this split (0.1f * 0.8f and 0.1f * 0.4f give the same bits).
    float flExtraTime = flDuration * 0.2f;
    float flRiseTime = flExtraTime * 0.4f + 0.1f;
    float flFallTime = flExtraTime * 0.2f + 0.2f;
    float flFallStart = flDuration - flFallTime;

    float flScale;
    if (m_flElapsed >= flRiseTime) {
        flScale = 1.0f;
        if (m_flElapsed > flFallStart) {
            flScale = 1.0f - (m_flElapsed - flFallStart) / flFallTime;
        }
    } else {
        flScale = m_flElapsed / flRiseTime;
    }
    m_flScale = flScale;

    float flWideAngle = m_flElapsed * (-k_flTwoPi / k_flWideCircleSeconds);
    float flSmallAngle = m_flElapsed * (k_flTwoPi / k_flSmallCircleSeconds);
    Vector vecPosition;
    vecPosition.x = m_vStartOrigin.x + sinf(flWideAngle) * (k_flWideCircleRadius * flScale) + sinf(flSmallAngle) * (k_flSmallCircleRadius * flScale);
    vecPosition.y = m_vStartOrigin.y + cosf(flWideAngle) * (k_flWideCircleRadius * flScale) + cosf(flSmallAngle) * (k_flSmallCircleRadius * flScale);
    vecPosition.z = m_vStartOrigin.z;
    Server_EulSetAbsOrigin(pParent->m_pGameSceneNode, &vecPosition);

    float flTurningTime = flFallStart - flRiseTime;
    QAngle angFacing = pParent->m_pGameSceneNode->GetAbsAngles();
    angFacing.x = 0.0f;
    angFacing.z = 0.0f;
    if (m_flElapsed > flRiseTime && m_flElapsed <= flFallStart) {
        float flTurns = floorf((flTurningTime - 0.6f) / k_flTurnSeconds + 1.0f);
        angFacing.y += flTurns * dt * 360.0f / flTurningTime;
    }
    SpriteOrientedDetail::SceneNodeSetAbsAngles(pParent->m_pGameSceneNode, &angFacing);
}
