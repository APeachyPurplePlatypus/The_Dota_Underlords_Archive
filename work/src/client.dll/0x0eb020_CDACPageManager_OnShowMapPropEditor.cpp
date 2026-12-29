// src: str "DACShowMapPropEditor" registered at client.dll:0xe8ad0, "PropList" at 0xeb19a
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_page_manager.h"
#include "source2/panorama_event0.h"
#include "source2/client_panorama_play_postgame_event_parsers.h"
#include "source2/client_dac_map_prop_editor.h"
#include "include/p3_dac_ui_factory_panels.h"

// src: str "DACMapPropEditorPropAssigned" at client.dll:0x13ad0
DECLARE_UI_EVENT0(DACMapPropEditorPropAssigned, CUIEvent0);

bool CDACPageManager::OnShowMapPropEditor() {
    auto* pPage = EnsurePage<CDAC_DB_Page_Map_Prop_Editor>();
    auto* pPropList = static_cast<CDAC_UI_MapPropList*>(pPage->FindChildInLayoutFileRequired("PropList"));
    pPropList->RefreshProps();
    panorama::UIEngine()->DispatchEvent(DACMapPropEditorPropAssigned::MakeEvent(nullptr));

    constexpr int kMapEditorTransition = 5;
    auto* pShowEvent = CreateUIEvent_DACShowMapPropEditor(this);
    ShowPage(pPage, pShowEvent, kMapEditorTransition);
    return true;
}
