#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"

extern ConVar dac_edit_all_underlords; // src: str - client.dll:0x9170
extern panorama::CPanoramaSymbol g_Event_DACUnderlordsViewChange;
extern panorama::CPanoramaSymbol g_Event_DACSelectActiveUnderlord;
extern panorama::CPanoramaSymbol g_Event_DACResolutionChanged;

// src: RTTI - CDAC_DB_Page_Underlords, client.dll:0xe2280
CDAC_DB_Page_Underlords::CDAC_DB_Page_Underlords(panorama::CPanel2D* parent, const char* panelID)
    : CDAC_DB_Page(parent, panelID)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_underlords.xml", false, false);
    m_pUnderlordsBody = FindChildInLayoutFileRequired("UnderlordsBody");
    m_nCurrentUnderlord = 0;

    if (g_pUIEngine)
        g_pUIEngine->RegisterEventHandler(g_Event_DACUnderlordsViewChange, this,
            panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Underlords::OnHorizontalStep));

    if (auto* event = EventDefinitions().GetCurrentEvent()) {
        CUtlVector<UnderlordID_t> underlords;
        event->GetUnderlords(&underlords);
        if (dac_edit_all_underlords.GetBool()) {
            underlords.RemoveAll();
            enum : uint8_t { firstUnderlord = 1, secondUnderlord = 2, thirdUnderlord = 3, fourthUnderlord = 4 };
            UnderlordID_t id;
            id.m_Value = firstUnderlord;
            underlords.AddToTail(id);
            id.m_Value = secondUnderlord;
            underlords.AddToTail(id);
            id.m_Value = thirdUnderlord;
            underlords.AddToTail(id);
            id.m_Value = fourthUnderlord;
            underlords.AddToTail(id);
        }

        for (auto id : underlords) {
            auto* config = new CDAC_UI_UnderlordConfig(m_pUnderlordsBody, CFmtStr("Underlord_%d", id.m_Value));
            config->SetUnderlord(id);
        }
    }

    for (int i = 0; i < m_pUnderlordsBody->GetChildCount(); ++i) {
        auto* current = static_cast<CDAC_UI_UnderlordConfig*>(m_pUnderlordsBody->GetChild(i));
        auto* previous = i > 0 ? static_cast<CDAC_UI_UnderlordConfig*>(m_pUnderlordsBody->GetChild(i - 1)) : nullptr;
        auto* next = i < m_pUnderlordsBody->GetChildCount() - 1
            ? static_cast<CDAC_UI_UnderlordConfig*>(m_pUnderlordsBody->GetChild(i + 1)) : nullptr;
        current->m_pPanel->SetHasClass("PreviousHidden",
            (previous ? previous->m_nUnderlordID : UnderlordID_t()).m_Value == 0);
        current->m_pPanel->SetHasClass("NextHidden",
            (next ? next->m_nUnderlordID : UnderlordID_t()).m_Value == 0);
    }

    if (g_pUIEngine)
        g_pUIEngine->RegisterEventHandler(g_Event_DACSelectActiveUnderlord, this,
            panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Underlords::SelectCurrentUnderlord));
    if (g_pUIEngine)
        g_pUIEngine->RegisterForUnhandledEvent(g_Event_DACResolutionChanged,
            panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Underlords::OnResolutionChanged));
}

#include "include/dac_event_underlords.inl"
