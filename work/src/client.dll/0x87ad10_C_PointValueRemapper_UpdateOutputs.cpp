// src: RTTI .?AVC_PointValueRemapper@@; schema enum ValueRemapperOutputType_t; called by UpdateRemapValue (client.dll:0x87a300) and 0x87a900
#include "source2/client_point_value_remapper.h"
#include "source2/client_base_animating_sequence.h"
#include "include/w193_entity_lookup.h"

// client.dll:0x87ad10 (566 B); guess: name
void C_PointValueRemapper::UpdateOutputs(float flValue) {
    switch (m_nOutputType) {
    case OutputType_AnimationCycle:
        for (int i = m_hOutputEntities.Count() - 1; i >= 0; --i) {
            C_BaseEntity* pEntity = EntityFromHandle(m_hOutputEntities[i]);
            C_BaseAnimating* pAnimating = pEntity ? pEntity->GetBaseAnimating() : nullptr;
            if (pAnimating)
                SetCycle(pAnimating, flValue);
        }
        break;
    case OutputType_RotationX:
    case OutputType_RotationY:
    case OutputType_RotationZ:
        for (int i = m_hOutputEntities.Count() - 1; i >= 0; --i) {
            if (C_BaseEntity* pEntity = EntityFromHandle(m_hOutputEntities[i])) {
                QAngle angles = pEntity->m_pGameSceneNode->GetAbsAngles();
                angles[m_nOutputType - OutputType_RotationX] = flValue * 360.0f;
                EntityFromHandle(m_hOutputEntities[i])->m_pGameSceneNode->SetAbsAngles(angles);
            }
        }
        break;
    }
}
