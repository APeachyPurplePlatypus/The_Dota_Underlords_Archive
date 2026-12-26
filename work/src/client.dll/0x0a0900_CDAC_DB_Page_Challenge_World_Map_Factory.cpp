// src: RTTI .?AVCDAC_DB_Page_Challenge_World_Map@@ (client.dll:0x0a0900, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x0a5870 (sizeof == 0x348).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_DB_Page_Challenge_World_Map : public CPanel2D {
public:
    CDAC_DB_Page_Challenge_World_Map(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0a5870

    uint64_t m_aFields[101]; // +0x20..+0x348
};
static_assert(sizeof(CDAC_DB_Page_Challenge_World_Map) == 0x348, "CDAC_DB_Page_Challenge_World_Map size");

// client.dll:0x0a0900
CPanel2D* CreatePanel_CDAC_DB_Page_Challenge_World_Map(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Challenge_World_Map(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
