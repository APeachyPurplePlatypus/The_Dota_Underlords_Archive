// src: RTTI .?AVCDAC_UI_InventoryItem@@ (client.dll): constructor; str "ParticleScenePanel".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_inventoryitem.h"

using namespace panorama;

// client.dll:0x169040
CDAC_UI_InventoryItem::CDAC_UI_InventoryItem(CPanel2D* pParent, const char* pchPanelID)
    : CButton(pParent, pchPanelID), m_nItemDef(0), m_bDragging(false), m_nSlot(-1),
      m_nEntIndex(-1), m_bPlacing(false), m_pPlacementTarget(nullptr), m_pParticleScenePanel(nullptr), m_pOwner(nullptr),
      m_bMouseOver(false), m_bLocked(false), m_nOwnerPlayerSlot(-1)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_inventory_item.xml", false, false);
    RegisterEventHandler(g_Event_DACInventoryMouseOver, this, this, &CDAC_UI_InventoryItem::OnInventoryMouseOver);
    RegisterEventHandler(g_Event_DACInventoryMouseOut, this, this, &CDAC_UI_InventoryItem::OnInventoryMouseOut);
    RegisterEventHandler(g_Event_DACInventoryDigitalNavigateOver, this, this, &CDAC_UI_InventoryItem::OnInventoryDigitalNavigateOver);
    RegisterEventHandler(g_Event_DACInventoryDigitalNavigateHover, this, this, &CDAC_UI_InventoryItem::OnInventoryDigitalNavigateHover);
    RegisterEventHandler(g_Event_DACInventoryItemActivate, this, this, &CDAC_UI_InventoryItem::OnInventoryItemActivate);
    RegisterForUnhandledEvent(g_Event_DACInventoryItemPlacementDigitalNavigateSelect, this, &CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateSelect);
    RegisterForUnhandledEvent(g_Event_DACInventoryItemPlacementDigitalNavigateCancel, this, &CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateCancel);
    RegisterEventHandler(g_Event_DACInventoryItemPlacementDigitalNavigateStart, this, this, &CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateStart);
    RegisterForUnhandledEvent(g_Event_DACInventoryItemPlacementDigitalNavigateNextHero, this, &CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateNextHero);
    RegisterForUnhandledEvent(g_Event_DACInventoryItemPlacementDigitalNavigateUnequip, this, &CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateUnequip);
    RegisterForUnhandledEvent(g_Event_DACItemBeingPlaced, this, &CDAC_UI_InventoryItem::OnItemBeingPlaced);
    panorama::IUIPanel* pParticleScenePanel = m_pPanel->FindChildInLayoutFileRequired("ParticleScenePanel");
    m_pParticleScenePanel = pParticleScenePanel ? static_cast<CPanel2D*>(pParticleScenePanel->ClientPtr()) : nullptr;
    RegisterEventHandler(g_Event_DragStart, this, this, &CDAC_UI_InventoryItem::OnDragStart);
    RegisterEventHandler(g_Event_DragEnd, this, this, &CDAC_UI_InventoryItem::OnDragEnd);
    RegisterEventHandler(g_Event_DragDrop, this, this, &CDAC_UI_InventoryItem::OnDragDrop);
    RegisterForUnhandledEvent(g_Event_DACHudUpdate, this, &CDAC_UI_InventoryItem::OnHudUpdate);
}
