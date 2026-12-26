// src: RTTI .?AVCDAC_UI_SettingsEnumDropDown@@ (client.dll:0x1fd150, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1fd7e0 (sizeof == 0x70).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_SettingsEnumDropDown : public CPanel2D {
public:
    CDAC_UI_SettingsEnumDropDown(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1fd7e0

    uint64_t m_aFields[10]; // +0x20..+0x70
};
static_assert(sizeof(CDAC_UI_SettingsEnumDropDown) == 0x70, "CDAC_UI_SettingsEnumDropDown size");

// client.dll:0x1fd150
CPanel2D* CreatePanel_CDAC_UI_SettingsEnumDropDown(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_SettingsEnumDropDown(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
