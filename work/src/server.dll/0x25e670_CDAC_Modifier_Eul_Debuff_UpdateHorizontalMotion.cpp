// src: RTTI CDAC_Modifier_Eul_Debuff, server.dll:0xd5f4c8 slot 93.
// src: guess - UpdateHorizontalMotion orbits the parent and spins it between lift and drop.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_modifier_eul.h"

void CDAC_Modifier_Eul_Debuff::UpdateHorizontalMotion(CBaseEntity* pParent, float dt)
{
    m_flElapsed += dt;
    const float duration = GetDuration();
    const float lift = 0.1f + duration * (0.4f * 0.2f);
    const float drop = 0.2f + duration * (0.2f * 0.2f);
    const float descent = duration - drop;
    float scale;
    if (m_flElapsed >= lift)
    {
        scale = 1.0f;
        if (m_flElapsed > descent)
            scale -= (m_flElapsed - descent) / drop;
    }
    else
        scale = m_flElapsed / lift;
    m_flScale = scale;

    constexpr double turn = 6.283185307179586;
    const float slow = float(m_flElapsed * (-turn / 1.5f));
    const float fast = float(m_flElapsed * (turn / 0.7f));
    Vector pos;
    pos.x = m_vStartOrigin.x + sinf(slow) * (30.0f * scale);
    pos.y = m_vStartOrigin.y + cosf(slow) * (30.0f * scale);
    pos.x += sinf(fast) * (20.0f * scale);
    pos.y += cosf(fast) * (20.0f * scale);
    pos.z = m_vStartOrigin.z;
    Server_EulSetAbsOrigin(pParent->m_pGameSceneNode, &pos);

    const float spinTime = descent - lift;
    QAngle angles = pParent->m_pGameSceneNode->GetAbsAngles();
    angles.x = angles.z = 0.0f;
    if (m_flElapsed > lift && m_flElapsed <= descent)
    {
        const float turns = floorf((spinTime - 0.6f) / 0.45f + 1.0f);
        angles.y += dt * turns * 360.0f / spinTime;
    }
    Server_EulSetAbsAngles(pParent->m_pGameSceneNode, &angles);
}
