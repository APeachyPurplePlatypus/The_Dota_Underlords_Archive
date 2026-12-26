#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"

// src: RTTI CDAC_Modifier_Sand_King_BurrowStrike
class CDAC_Modifier_Sand_King_BurrowStrike : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    Vector m_vecDestination; // src: str "x", "y", "z" in OnCreated (0x105900)
    bool m_bStarted;
};
static_assert(offsetof(CDAC_Modifier_Sand_King_BurrowStrike, m_vecDestination) == 0x840, "destination");
static_assert(offsetof(CDAC_Modifier_Sand_King_BurrowStrike, m_bStarted) == 0x84c, "started");

// src: guess - slot 67 teleports the caster and records the emergence gesture once.
void CDAC_Modifier_Sand_King_BurrowStrike::OnIntervalThink()
{
    if (m_bStarted)
        return;

    m_bStarted = true;
    GetModifierCaster(this)->Teleport(&m_vecDestination, nullptr, nullptr);
    RecordStartGesture(GetModifierCaster(this), 0x621, -999.0f, -999.0f, 8, 0.0f);
}
