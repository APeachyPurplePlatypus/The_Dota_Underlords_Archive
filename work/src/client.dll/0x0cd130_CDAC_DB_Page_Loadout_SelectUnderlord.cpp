// src: RTTI .?AVCDAC_DB_Page_Loadout@@, str "UnderlordClass", "selected_underlord_name"
#include "include/w181_dac_event_schema.h"
#include "source2/client_db_page_loadout.h"
#include "source2/client_beam.h"
#include "source2/client_entity_handle_lookup.h"

void CDAC_DB_Page_Loadout::SelectUnderlord(int nUnderlordID) {
    const auto showUnderlord = [](CDAC_UI_UnderlordScenePanel* pScenePanel, UnderlordID_t unUnderlordID) {
        C_BaseEntity* pUnderlord = ClientEntityFromHandle(pScenePanel->m_hUnderlord);
        if (pUnderlord && !pScenePanel->m_bField90) {
            auto* particles = reinterpret_cast<CBeamParticleProperty*>(pUnderlord->m_Particles);
            particles->StopEmissionAndDestroyImmediately(nullptr);
            UTIL_Remove(ClientEntityFromHandle(pScenePanel->m_hUnderlord));
            pScenePanel->m_hUnderlord = CBaseHandle();
        }
        pScenePanel->m_bField88 = false;
        pScenePanel->m_nUnderlordID = unUnderlordID;
        pScenePanel->m_bLayoutTraversed = true;
    };

    m_unUnderlordID.m_Value = static_cast<uint8_t>(nUnderlordID);
    showUnderlord(m_pItemScenePanel, m_unUnderlordID);
    showUnderlord(m_pCategoryScenePanel, m_unUnderlordID);

    CUtlString strUnderlord;
    strUnderlord.Format("DAC_Underlord_%u", m_unUnderlordID.m_Value);
    SwitchClass("UnderlordClass", strUnderlord.Get());
    SetDialogVariableLocString("selected_underlord_name", strUnderlord.Get());

    CDACEventSchema::GetActiveSchema()->SetSelectedUnderlord(m_unUnderlordID);
    ShowItem(INVALID_ITEM_DEF_INDEX);
}
