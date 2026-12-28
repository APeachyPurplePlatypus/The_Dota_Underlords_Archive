// src: event "DragStart" registered by the constructor (client.dll:0x2390c7); str "Dragging"
#define PANORAMA_GAME_INLINE_NEW // the drag panel is allocated in place (client.dll:0x2392e2)
#include "../../include/source2/client_dac_ui_unit_scene_panel.h"
#include "../../include/source2/client_entity_handle_lookup.h"
#include "../../include/source2/panorama_fillcolor_p17.h" // CUILength
#include "../../include/source2/panorama_panel2d.h"

// client.dll:0x239270 (492 B)
bool CDAC_UI_UnitScenePanelInteract::OnDragStart(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, panorama::IDragStartCallbacks* pDrag) {
    if (!hPanel.GetUIPanel())
        return false;

    AddClass("Dragging");

    panorama::CImagePanel* pDragPanel = new panorama::CImagePanel(this, "");
    pDragPanel->SetSize(panorama::CUILength{10.0f, 1}, panorama::CUILength{10.0f, 1});
    pDrag->SetDisplayPanel(pDragPanel->UIPanel());
    pDrag->SetOffsetX(static_cast<int>(pDragPanel->GetStyleWidth().GetValue() * 0.5f));
    pDrag->SetOffsetY(static_cast<int>(pDragPanel->GetStyleHeight().GetValue() * 0.5f));
    pDrag->SetRemovePositionBeforeDrop(false);
    m_hDragPanel.SetClient(pDragPanel);

    CBaseHandle hUnit = m_hPreviewUnit;
    C_BaseEntity* pUnit = ClientEntityFromHandle(hUnit);
    C_DAC_NPC* pNpc = nullptr;
    if (pUnit && pUnit->m_bIsDACNPC)
        pNpc = reinterpret_cast<C_DAC_NPC*>(pUnit);
    m_pDraggedUnit = pNpc;
    UpdateDragPosition();
    return true;
}
