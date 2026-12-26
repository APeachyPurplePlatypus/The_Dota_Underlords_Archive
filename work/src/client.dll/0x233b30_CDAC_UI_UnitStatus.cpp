// src: RTTI .?AVCDAC_UI_UnitStatus@@ (client.dll): constructor; str "StatusIcon".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_unitstatus.h"

using namespace panorama;

// client.dll:0x233b30
CDAC_UI_UnitStatus::CDAC_UI_UnitStatus(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_nUnitEntIndex(-1), m_nPreviousUnitEntIndex(-1), m_nAbilityEntIndex(-1),
      m_bHasLegendary(false)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_unit_status.xml", false, false);
    RegisterForUnhandledEvent(g_Event_DACSelectedUnitModified, this, &CDAC_UI_UnitStatus::OnSelectedUnitModified);
    RegisterEventHandler(g_Event_DACUnitShowAbilityTooltip, this, this, &CDAC_UI_UnitStatus::OnUnitShowAbilityTooltip);
    RegisterEventHandler(g_Event_DACUnitHideAbilityTooltip, this, this, &CDAC_UI_UnitStatus::OnUnitHideAbilityTooltip);
    RegisterEventHandler(g_Event_DACUnitStatusAbilitySelected, this, this, &CDAC_UI_UnitStatus::OnUnitStatusAbilitySelected);
    RegisterEventHandler(g_Event_DACUnitShowLegendaryTooltip, this, this, &CDAC_UI_UnitStatus::OnUnitShowLegendaryTooltip);
    RegisterEventHandler(g_Event_DACUnitHideLegendaryTooltip, this, this, &CDAC_UI_UnitStatus::OnUnitHideLegendaryTooltip);
    RegisterEventHandler(g_Event_DACUnitActivateLegendaryPopup, this, this, &CDAC_UI_UnitStatus::OnUnitActivateLegendaryPopup);
    m_pPanel->SetAcceptsInput(true);
    panorama::IUIPanel* pAbilitySnippetContainer = m_pPanel->FindChildInLayoutFileRequired("AbilitySnippetContainer");
    m_pAbilitySnippetContainer = pAbilitySnippetContainer ? static_cast<CPanel2D*>(pAbilitySnippetContainer->ClientPtr()) : nullptr;
    panorama::IUIPanel* pHealthBar = m_pPanel->FindChildInLayoutFileRequired("HealthBar");
    m_pHealthBar = pHealthBar ? static_cast<CPanel2D*>(pHealthBar->ClientPtr()) : nullptr;
    panorama::IUIPanel* pAbilityCooldown = m_pPanel->FindChildInLayoutFileRequired("AbilityCooldown");
    m_pAbilityCooldown = pAbilityCooldown ? static_cast<CPanel2D*>(pAbilityCooldown->ClientPtr()) : nullptr;
    panorama::IUIPanel* pUnitPortraitView = m_pPanel->FindChildInLayoutFile("UnitPortraitView");
    m_pUnitPortraitView = pUnitPortraitView ? static_cast<CPanel2D*>(pUnitPortraitView->ClientPtr()) : nullptr;
    panorama::IUIPanel* pStatusIcon = m_pPanel->FindChildInLayoutFileRequired("StatusIcon");
    m_pStatusIcon = pStatusIcon ? static_cast<CPanel2D*>(pStatusIcon->ClientPtr()) : nullptr;
}
