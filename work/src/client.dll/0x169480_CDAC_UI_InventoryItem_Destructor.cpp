// src: RTTI .?AVCDAC_UI_InventoryItem@@, deleting destructor at client.dll:0x169480.
// src: str "IsDraggingItem" - clear the shared drag state and retire our drag panel.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p9_dac_ui_inventoryitem.h"
#include "source2/client_dac_map_prop.h"

extern panorama::CPanel2D* g_pInventoryHud; // src: client.dll:0x1131c08
extern CDacWpParticleLink g_hInventoryDragEffect; // src: client.dll:0x1158ef8

// src: guess - resolve the drag panel, invalidating stale handles.
static panorama::CPanel2D* GetDragPanel(const panorama::CPanelPtr<panorama::CPanel2D>& panel)
{
    using namespace panorama;
    if (panel.m_Handle == g_InvalidPanelHandle || !g_pUIEngine)
        return nullptr;
    IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(panel.m_Handle);
    if (pPanel)
        return static_cast<CPanel2D*>(pPanel->ClientPtr());
    panel.m_Handle = g_InvalidPanelHandle;
    return nullptr;
}

CDAC_UI_InventoryItem::~CDAC_UI_InventoryItem()
{
    if (g_pInventoryHud)
        g_pInventoryHud->m_pPanel->SetHasClass("IsDraggingItem", false);

    if (g_hInventoryDragEffect.m_pOwner) {
        DacMapProp_StopParticle(g_hInventoryDragEffect.m_pOwner, false, true, true, true);
        g_hInventoryDragEffect.Reset();
    }

    if (GetDragPanel(m_hDragPanel))
        GetDragPanel(m_hDragPanel)->DeleteAsync(0.0f);
}
