// src: event "DACEquipLoadoutFailed", job "CDAC_UI_EquipControl::OnEquipSuccess" (the shipped name)
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_dac_ui_quick_equip_button.h"
#include "../../include/source2/client_ui_active_popup_manager.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// The capture default is kept although nothing is captured: a lambda without one also gets a conversion to a function
// pointer, which calls the body a second time, and the body then stays a call in slot 7 of the job.
// client.dll:0x1e10a0
bool CDAC_UI_QuickEquipButton::OnEquipLoadoutFailed(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel,
                                                    item_definition_index_t unItemDef) {
    if (!m_bEquipInProgress)
        return false;
    m_bEquipInProgress = false;
    m_pPanel->SetHasClass("EquipInProgress", false);
    GCSDK::StartLambdaJob("CDAC_UI_EquipControl::OnEquipSuccess", [=] {
        ShowMessagePopup(GetActivePopupManager(), "#DAC_LoadoutEquip_Failed_Title", "#DAC_LoadoutEquip_Failed_Body");
    });
    Update();
    return true;
}
