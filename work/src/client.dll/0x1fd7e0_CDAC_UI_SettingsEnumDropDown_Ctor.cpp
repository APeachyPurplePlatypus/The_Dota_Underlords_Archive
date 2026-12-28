// Constructor of the settings drop-down: its menu moves to the layer below the root panel, above the settings dialog.
// Linked with /GL: only the link reads g_pUIEngine before the two stores to m_nSetting and m_Slot (client.dll:0x1fd820).
#include "../../include/source2/client_settings_enum_dropdown.h"
#include "../../include/source2/panorama/multiple_base_delegate.h"

extern panorama::CPanoramaSymbol g_Event_DropDownSelectionChanged; // src: client.dll:0x104cde0

// client.dll:0x1fd7e0 (457 B)
CDAC_UI_SettingsEnumDropDown::CDAC_UI_SettingsEnumDropDown(panorama::CPanel2D* pParent, const char* pchPanelID)
    : CDropDown(pParent, pchPanelID)
    , m_ConVar("", true)
    , m_nSetting(UINT64_MAX)
    , m_Slot(-1) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterEventHandler(g_Event_DropDownSelectionChanged, this,
                                          panorama::MakeMultipleBaseDelegate(this, &CDAC_UI_SettingsEnumDropDown::OnSelectionChanged));

    panorama::CPanel2D* pLayer = pParent;
    while (pLayer && pLayer->GetParentClient() && pLayer->GetParentClient()->GetParentClient())
        pLayer = pLayer->GetParentClient();

    panorama::CPanelPtr<panorama::CDropDownMenu> hMenu = m_pDropDownMenu;
    panorama::CDropDownMenu* pMenu = ResolveMenu(hMenu);
    pMenu->m_pPanel->SetParent(pLayer ? pLayer->UIPanel() : nullptr);
}
