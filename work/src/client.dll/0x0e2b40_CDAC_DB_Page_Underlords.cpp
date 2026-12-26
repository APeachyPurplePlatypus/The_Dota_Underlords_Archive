// src: RTTI CDAC_DB_Page_Underlords, client.dll:0x0e2b40
#include "include/w193_entity_lookup.h"
#include "include/dac_event_definition.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/client_beam.h"

// src: guess - clear the previous portrait entity and reset the page view.
extern "C" void ResetUnderlordPortrait(CDAC_DB_Page_Underlords*) {
    UnderlordID_t selected = CDACEventSchema::GetActiveSchema()->GetSelectedUnderlord();
    auto portrait = g_pDACUIMain->m_pUnderlordPortrait;
    auto entity = EntityFromHandle(portrait->m_hUnderlord);
    if (entity && !portrait->m_bField90) {
        auto particles = static_cast<CBeamParticleProperty*>(static_cast<void*>(entity->m_Particles));
        particles->StopEmissionAndDestroyImmediately(nullptr);
        UTIL_Remove(EntityFromHandle(portrait->m_hUnderlord));
        portrait->m_hUnderlord = CBaseHandle();
    }
    portrait->m_bField88 = false;
    portrait->m_nUnderlordID = selected;
    portrait->m_bLayoutTraversed = true;
    portrait->m_bField33 = true;
    portrait->m_nFieldBC = 0x6d7;
    g_pDACUIMain->SwitchClass("UnderlordPageViewing", "UnderlordPageViewingNOTHING");
}
