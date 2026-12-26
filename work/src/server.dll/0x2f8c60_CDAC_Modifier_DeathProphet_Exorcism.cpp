// src: RTTI CDAC_Modifier_DeathProphet_Exorcism, server.dll vtable 0xdd98f0
#include "source2/dac_modifier.h"
#include "source2/mathlib/vector.h"

// src: guess - server.dll:0x2bce50, checks health before removing a living unit.
void KillLivingUnit(CDAC_NPC* pUnit);

// src: guess - OnIntervalThink (0x2f7760) advances each spirit toward its
// target and queues expired spirits for the same removal loop at 0x2f8850.
struct ExorcismSpirit {
    Vector m_vecPosition;
    Vector m_vecSpawnPosition;
    Vector m_vecVelocity;
    Vector m_vecDirection;
    Vector m_vecTargetPosition;
    CDAC_NPC* m_pTarget;
    bool m_bUseTargetPosition;
    int m_nDamageDealt;
    CDAC_NPC* m_pSpirit;
};
static_assert(sizeof(ExorcismSpirit) == 0x58, "spirit stride");
static_assert(offsetof(ExorcismSpirit, m_pSpirit) == 0x50, "spirit NPC");

class CDAC_Modifier_DeathProphet_Exorcism : public CDAC_Modifier {
public:
    void OnDestroy() override;
    CUtlVector<ExorcismSpirit> m_vecSpirits;
};
static_assert(offsetof(CDAC_Modifier_DeathProphet_Exorcism, m_vecSpirits) == 0x840, "spirits");

// src: guess - CDAC_Modifier slot 71, remove each remaining spirit on destruction.
void CDAC_Modifier_DeathProphet_Exorcism::OnDestroy()
{
    for (int i = m_vecSpirits.Count() - 1; i >= 0; --i) {
        if (i < m_vecSpirits.Count() && i >= 0) {
            if (CDAC_NPC* pSpirit = m_vecSpirits[i].m_pSpirit)
                KillLivingUnit(pSpirit);
            m_vecSpirits.Remove(i);
        }
    }
}
