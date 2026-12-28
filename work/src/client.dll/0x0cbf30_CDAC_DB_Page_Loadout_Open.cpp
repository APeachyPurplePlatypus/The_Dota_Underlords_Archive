// src: RTTI .?AVCDAC_DB_Page_Loadout@@; str "CategorySelect", "account_id", "#DAC_Underlord_%u", "selected_underlord_name"
#include "include/dac_event_definition.h"
#include "source2/client_db_page_loadout.h"
#include "source2/client_underlord_scene_reload.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0x0cbf30 (506 B)
int32_t CDAC_DB_Page_Loadout::Open() {
    enum { TRANSITION_MODE_PUSH = 2 }; // guess: name

    m_unUnderlordID = CDACEventSchema::GetActiveSchema()->GetSelectedUnderlord();
    ShowItem(INVALID_ITEM_DEF_INDEX);
    SwitchClass("CurrentCategory", CFmtStr("Show%s", "CategorySelect"));
    SetDialogVariable("account_id", g_unLocalAccountID);
    SelectUnderlord(m_unUnderlordID);
    SetDialogVariableLocString("selected_underlord_name", CFmtStr("#DAC_Underlord_%u", m_unUnderlordID.m_Value));
    ShowUnderlord(m_pCategoryScenePanel, m_unUnderlordID);
    return TRANSITION_MODE_PUSH;
}
