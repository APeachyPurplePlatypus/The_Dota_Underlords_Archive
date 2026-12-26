// src: RTTI .?AVCDAC_UI_UnitScenePanel@@ (vtable client.dll:0xd53120; base CDAC_UI_ScenePanel, ctor 0x1ecea0);
//      str "unitID", "usePortraitData", "usePortraitCamera", "usePortraitLighting", "useDisabledLighting",
//          "cameraDistance", "cameraUp", "cameraLeft", "unitYaw", "cameraOrthographicSize" (BSetProperty 0x238a60),
//          "scripts/npc/portraits.txt" (0x236aa0).
//      Panel factory (client.dll:0x236480, 225 B) with inlined constructor.
// src: guess - free-function name CreatePanel_CDAC_UI_UnitScenePanel, UnitSceneActivityOverride_t element struct,
//      and member names m_nUnitRank / m_pSourceUnit / m_hPreviewUnit / m_pPortraitKV / m_bOverrideActivity / m_vecActivityOverrides.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_dac_ui_unit_scene_panel.h"

using namespace panorama;

// client.dll:0x236480
CPanel2D* CreatePanel_CDAC_UI_UnitScenePanel(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_UnitScenePanel(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
