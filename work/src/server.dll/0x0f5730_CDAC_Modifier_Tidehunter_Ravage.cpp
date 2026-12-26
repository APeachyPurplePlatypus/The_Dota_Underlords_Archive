#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/tier1/keyvalues.h"

// src: RTTI CDAC_Modifier_Tidehunter_Ravage
class CDAC_Modifier_Tidehunter_Ravage : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    // src: guess - UpdateMotion (0x0f59c0) advances elapsed time and OnMotionFinished (0x0f5930) restores pitch.
    float m_flStartHeight;
    float m_flElapsedTime;
    bool m_bDamageApplied;
    float m_flOriginalPitch;
    QAngle m_angRotation;
    int m_nDamage;
};
static_assert(offsetof(CDAC_Modifier_Tidehunter_Ravage, m_angRotation) == 0x850, "rotation");
static_assert(offsetof(CDAC_Modifier_Tidehunter_Ravage, m_nDamage) == 0x85c, "damage");

// src: guess - initialize Ravage motion, save the parent's pitch and start the airborne gesture.
void CDAC_Modifier_Tidehunter_Ravage::OnCreated(KeyValues* pKV)
{
    m_flElapsedTime = 0.0f;
    m_bDamageApplied = false;
    m_nDamage = pKV->GetInt("damage");
    m_flStartHeight = 0.0f;
    m_flElapsedTime = 0.0f;
    m_angRotation = GetModifierParent(this)->m_pGameSceneNode->GetAbsAngles();
    m_flOriginalPitch = m_angRotation.x;
    RecordStartGesture(GetModifierParent(this), 0x5e4, 0.2f, 0.2f, 8, 0.0f);
}
