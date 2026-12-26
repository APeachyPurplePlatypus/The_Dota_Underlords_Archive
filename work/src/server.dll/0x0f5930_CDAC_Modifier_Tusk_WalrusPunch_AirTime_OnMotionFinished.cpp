// src: RTTI CDAC_Modifier_Tusk_WalrusPunch_AirTime, slot 23 (also folded with Tidehunter_Ravage).
#include "include/dac_modifier_events.h"

#include "source2/server_dac_modifier_lifecycle.h"
#include "source2/server_sprite_oriented.h"

// src: guess - restore the parent's pitch after the base motion finishes.
void CDAC_Modifier_Tusk_WalrusPunch_AirTime::OnMotionFinished()
{
    CDAC_Modifier::OnMotionFinished();
    m_angRotation.x = m_flOriginalPitch;
    SpriteOrientedDetail::SceneNodeSetAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &m_angRotation);
}
