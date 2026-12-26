// src: RTTI .?AVCDAC_UI_UnitModifiers@@ (handlers registered by the panel factory client.dll:0x232eb0);
//      str "status_name", "StatusTooltip", "modifier_name"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_modifier_names.h"
#include "source2/client_ui_unit_modifiers.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/panorama_event.h"
#include "source2/tier1/configvalue.h"
#include "source2/tier1/fmtstr.h"

using namespace panorama;

extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78 "Set UI Input Mode ( 0 = touch, 1 = cursor )"

// guess: name. The localization token of each status, empty for the ones without an icon.
extern CUtlString g_StatusNames[]; // src: client.dll:0x114cf90 (filled by client.dll:0x1f250)

// guess: class shapes (event descriptors with MakeEvent); names from the registered event strings.
class UIShowCustomLayoutParametersTooltip {
public:
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pchTooltipID, const char* pchLayoutFile, const char* pchParameters); // src: client.dll:0x229260
};
class UIHideCustomLayoutTooltip {
public:
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pchTooltipID); // src: client.dll:0x229380
};

// Entry of a per-level list for a 1-based level, clamped to the last entry. guess: name
inline const CUtlString& GetStringForLevel(const CUtlVector<CUtlString>& vecStrings, int nLevel) {
    int nIndex = nLevel - 1;
    if (vecStrings.Count() == 0)
        return CUtlString::GetEmptyString();
    nIndex = (nIndex < vecStrings.Count() - 1) ? nIndex : (vecStrings.Count() - 1);
    if (nIndex < 0)
        return vecStrings[0];
    return vecStrings[nIndex];
}

// client.dll:0x2334e0
bool CDAC_UI_UnitModifiers::OnShowStatusIconTooltip(const CPanelPtr<IUIPanel>& hPanel, UnitStatusLabel eStatus) {
    if (dac_ui_input_mode.Get() == 0)
        return true;
    if (!g_StatusNames[eStatus].IsEmpty()) {
        m_pStatusContainer->m_pPanel->MarkStylesDirty(true);
        SetDialogVariableLocString("status_name", g_StatusNames[eStatus].Get());
        CUtlString strParameters = CFmtStr("status=%d", eStatus).Get();
        UIEngine()->DispatchEventAsync(0.0f, UIShowCustomLayoutParametersTooltip::MakeEvent(
            hPanel.GetUIPanel()->ClientPtr(), "StatusTooltip", "file://{resources}/layout/tooltips/tooltip_status.xml", strParameters.Get()));
    }
    return true;
}

// client.dll:0x2336e0
bool CDAC_UI_UnitModifiers::OnShowModifierIconTooltip(const CPanelPtr<IUIPanel>& hPanel, int nModifierNameID) {
    if (dac_ui_input_mode.Get() == 0)
        return true;
    const DAC_ModifierData_t* pModifier = g_pDACGameManager->FindModifierDefinitionByName(GetModifierName(nModifierNameID));
    if (pModifier) {
        m_pModifierContainer->m_pPanel->MarkStylesDirty(true);
        SetDialogVariableLocString("modifier_name", GetStringForLevel(pModifier->m_vecName, 1).Get());
        CUtlString strParameters = CFmtStr("modifier=%d", nModifierNameID).Get();
        if (!(m_strModifierTooltipID == strParameters)) {
            if (!m_strModifierTooltipID.IsEmpty())
                UIEngine()->DispatchEventAsync(0.0f, UIHideCustomLayoutTooltip::MakeEvent(m_pModifierContainer, m_strModifierTooltipID.Get()));
            m_strModifierTooltipID = strParameters;
        }
        UIEngine()->DispatchEventAsync(0.0f, UIShowCustomLayoutParametersTooltip::MakeEvent(
            hPanel.GetUIPanel()->ClientPtr(), m_strModifierTooltipID.Get(), "file://{resources}/layout/tooltips/tooltip_modifier.xml", strParameters.Get()));
    }
    m_nTooltipModifierNameID = nModifierNameID;
    return true;
}

// client.dll:0x233a20
bool CDAC_UI_UnitModifiers::OnHideModifierIconTooltip() {
    if (dac_ui_input_mode.Get() == 0)
        return true;
    if (!m_strModifierTooltipID.IsEmpty())
        UIEngine()->DispatchEventAsync(0.0f, UIHideCustomLayoutTooltip::MakeEvent(m_pModifierContainer, m_strModifierTooltipID.Get()));
    m_strModifierTooltipID.Set("");
    return true;
}
