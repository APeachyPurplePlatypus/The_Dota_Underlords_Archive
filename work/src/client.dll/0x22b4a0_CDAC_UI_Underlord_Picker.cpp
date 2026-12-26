// src: RTTI .?AVCDAC_UI_Underlord_Picker@@ (client.dll): constructor; str "file://{resources}/layout/dac_ui_underlord_picker.xml", "UnderlordSelectButton%d".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_underlord_picker.h"

using namespace panorama;

// client.dll:0x22b4a0
CDAC_UI_Underlord_Picker::CDAC_UI_Underlord_Picker(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_bOpen(false), m_bSelectionMade(false), m_bAllowInput(false)
{
    g_pUnderlordPicker = this;
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_underlord_picker.xml", false, false);
    m_pPanel->SetInputNamespace("dac_underlord_picker");
    RegisterEventHandler(g_Event_DACSelectUnderlord, this, this, &CDAC_UI_Underlord_Picker::OnSelectUnderlord);
    RegisterForUnhandledEvent(g_Event_DACOpenUnderlordPicker, this, &CDAC_UI_Underlord_Picker::OnOpenUnderlordPicker);
    RegisterForUnhandledEvent(g_Event_DACCloseUnderlordPicker, this, &CDAC_UI_Underlord_Picker::OnCloseUnderlordPicker);
    RegisterForUnhandledEvent(g_Event_DACPrivatePlayerStateUpdated, this, &CDAC_UI_Underlord_Picker::OnPrivatePlayerStateUpdated);
    RegisterForUnhandledEvent(g_Event_DACSelectedPlayerChanged, this, &CDAC_UI_Underlord_Picker::OnSelectedPlayerChanged);
    RegisterForUnhandledEvent(g_Event_DACUpdateSelectedPlayerData, this, &CDAC_UI_Underlord_Picker::OnUpdateSelectedPlayerData);
    RegisterForUnhandledEvent(g_Event_DACDevShowUnderlordPicker, this, &CDAC_UI_Underlord_Picker::OnDevShowUnderlordPicker);
    RegisterEventHandler(g_Event_DACUnderlordPickerAllowInput, this, this, &CDAC_UI_Underlord_Picker::OnUnderlordPickerAllowInput);
    RegisterEventHandler(g_Event_DACForceUnderlordUpdate, this, this, &CDAC_UI_Underlord_Picker::OnForceUnderlordUpdate);
    for (int i = 0; i < 4; i++) {
        m_pScenePanels[i] = FindChildInLayoutFileRequired(CFmtStr("UnderlordScenePanel%d", i));
        m_pSelectButtons[i] = FindChildInLayoutFileRequired(CFmtStr("UnderlordSelectButton%d", i));
    }
}
