// CDAC_Modifier_Enno_EscapeArtist::OnTakeDamage: the escape begins when the unit falls below the next health threshold.
// src: RTTI CDAC_Modifier_Enno_EscapeArtist; modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE; members as in OnCreated (0x382b70)
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"

class CDAC_Modifier_Enno_EscapeArtist : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params); // server.dll:0x383330

    CUtlVector<int32_t> m_vecEscapeHealthPct; // +0x840 str "escape_health_pct_1" to "escape_health_pct_3"
    float m_flStunDuration;                   // +0x858 str "stun_duration"
    float m_flEscapeLengthOut;                // +0x85c str "escape_length_out"
    float m_flEscapeLengthIn;                 // +0x860 str "escape_length_in"
    bool m_bEscapePending;                    // +0x864 guess: name
};
static_assert(offsetof(CDAC_Modifier_Enno_EscapeArtist, m_bEscapePending) == 0x864, "m_bEscapePending");

// server.dll:0x383330 (555 B)
CModifierFunctionResult CDAC_Modifier_Enno_EscapeArtist::OnTakeDamage(const CModifierParams& params)
{
    if (GetModifierParent(this) == EntityFromHandle(params.hunit)) {
        int32_t nHealthPct = GetParentUnit(this)->m_iHealth * 100 / GetParentUnit(this)->GetMaxHealth();
        for (int i = 0; i < m_vecEscapeHealthPct.Count(); ++i) {
            if (nHealthPct < m_vecEscapeHealthPct[i]) {
                m_vecEscapeHealthPct.Remove(i);
                m_bEscapePending = true;
                break;
            }
        }
    }
    return 0.0f;
}
