// CDAC_Modifier_Shadow_Demon_Soul_Catcher: takes a part of the unit's health and gives half of it back at the end.
// src: RTTI CDAC_Modifier_Shadow_Demon_Soul_Catcher; str "health_pct"
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "include/dac_unit_health.h"
#include "source2/server_dac_ability_cast.h"

class CDAC_Modifier_Shadow_Demon_Soul_Catcher : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x158c90
    void OnDestroy() override;               // server.dll:0x158e50

    int32_t m_nHealthPct;  // +0x840 str "health_pct"
    int32_t m_nHealthLost; // +0x844 guess: name
};
static_assert(offsetof(CDAC_Modifier_Shadow_Demon_Soul_Catcher, m_nHealthLost) == 0x844, "m_nHealthLost");

// server.dll:0x158e50 (403 B)
void CDAC_Modifier_Shadow_Demon_Soul_Catcher::OnDestroy()
{
    if (GetParentUnit(this)->IsAlive())
        SetHealthAboveZero(GetParentUnit(this), GetParentUnit(this)->m_iHealth + m_nHealthLost * 0.5f);
}
