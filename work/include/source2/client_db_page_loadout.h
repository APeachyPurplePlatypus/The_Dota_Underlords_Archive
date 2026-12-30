#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Loadout@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@ in client.dll:0x0cbe60)
// Canonical Source 2 CDAC_DB_Page_Loadout header

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "client_dac_postgame.h"
#include "client_dac_ui_underlord_scene_panel.h"
#include "client_panorama_uievent_factories_ext.h"
#include "econ_item_definition_index.h"
#include "tier1/utlvector.h"

extern const item_definition_index_t INVALID_ITEM_DEF_INDEX; // src: client.dll:0xd167e8; public TF2 name

struct CDacLoadoutSubState {
    void Shutdown(); // src: client.dll:0x0e7bd0
    ~CDacLoadoutSubState(); // src: client.dll:0x0b8bc0

    uint64_t m_aFields[11]; // +0x00..+0x58
};
static_assert(sizeof(CDacLoadoutSubState) == 0x58, "CDacLoadoutSubState size");

class CDAC_DB_Page_Loadout : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Loadout(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xcba30
    virtual ~CDAC_DB_Page_Loadout() override; // src: client.dll:0x0cbe60

    bool FUN_000ccdf0(const char* pszCategory); // src: client.dll:0x0ccdf0 (str "Show%s", "CurrentCategory")

    int32_t Open();                                          // src: client.dll:0x0cbf30
    // src: guess - the event forwards a 32-bit index at 0xcd114. Open widens the stored byte at 0xcbff7.
    void SelectUnderlord(int nUnderlordID); // client.dll:0x0cd130
    void SelectUnderlord(UnderlordID_t id) { SelectUnderlord(id.m_Value); }
    void ShowItem(item_definition_index_t unItemDefIndex);   // src: client.dll:0x0cc130; guess: name
    bool OnEquipItem(item_definition_index_t unItemDefIndex); // src: client.dll:0x0cccf0, job "CDAC_UI_EquipControl::EquipLoadoutItem"; guess: name
    bool OnEquipLoadoutSuccess(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel,
                               item_definition_index_t unItemDefIndex); // src: client.dll:0x0cd3d0 event "DACEquipLoadoutSuccess"

    CUtlVector<item_definition_index_t> m_vecSlots; // +0x28..+0x40 guess: element type (4 bytes; the active event fills it, client.dll:0x10e1f0)
    CDacLoadoutSubState m_LoadoutState;   // +0x40..+0x98
    bool m_bEquipInProgress;              // +0x98 guess: name (cleared with the class "EquipInProgress", 0xcd415)
    UnderlordID_t m_unUnderlordID;        // +0x99
    CDAC_UI_UnderlordScenePanel* m_pItemScenePanel;     // +0xa0 child id "UnderlordItemScenePanel"
    CDAC_UI_UnderlordScenePanel* m_pCategoryScenePanel; // +0xa8 child id "UnderlordCategoryScenePanel"
};
static_assert(offsetof(CDAC_DB_Page_Loadout, m_vecSlots) == 0x28, "CDAC_DB_Page_Loadout::m_vecSlots");
static_assert(offsetof(CDAC_DB_Page_Loadout, m_LoadoutState) == 0x40, "CDAC_DB_Page_Loadout::m_LoadoutState");
static_assert(offsetof(CDAC_DB_Page_Loadout, m_unUnderlordID) == 0x99, "loadout underlord");
static_assert(offsetof(CDAC_DB_Page_Loadout, m_pItemScenePanel) == 0xa0, "loadout item scene");
static_assert(offsetof(CDAC_DB_Page_Loadout, m_pCategoryScenePanel) == 0xa8, "CDAC_DB_Page_Loadout::m_pCategoryScenePanel");
static_assert(sizeof(CDAC_DB_Page_Loadout) == 0xb0, "CDAC_DB_Page_Loadout size");
