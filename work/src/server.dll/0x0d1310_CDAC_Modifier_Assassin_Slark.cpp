// src: RTTI CDAC_Modifier_Assassin_Slark, slot 68 (server.dll 0x0d1310).
#include "include/w192_dac_modifier_leap.h"

class CDAC_Modifier_Assassin_Slark : public CDAC_Modifier_Assassin_Leap {
public:
    void OnCreated(KeyValues* pKV) override;

    // src: guess - preserve the caster's current enemy before the leap starts.
    CDAC_NPC* m_pEnemyAtLeapStart;
};
static_assert(offsetof(CDAC_Modifier_Assassin_Slark, m_pEnemyAtLeapStart) == 0x880, "Slark leap target");

void CDAC_Modifier_Assassin_Slark::OnCreated(KeyValues* pKV)
{
    m_pEnemyAtLeapStart = GetModifierCaster(this)->GetCurrentEnemy();
    CDAC_Modifier_Assassin_Leap::OnCreated(pKV);
}
