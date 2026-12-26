// src: RTTI .?AVCMagnifingScrollList@panorama@@ (client.dll:0x0f2af0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x0f2e00 (sizeof == 0xd0).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

namespace panorama {
class CMagnifingScrollList : public CPanel2D {
public:
    CMagnifingScrollList(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0f2e00

    uint64_t m_aFields[22]; // +0x20..+0xd0
};
}
static_assert(sizeof(panorama::CMagnifingScrollList) == 0xd0, "CMagnifingScrollList size");

// client.dll:0x0f2af0
CPanel2D* CreatePanel_CMagnifingScrollList(const char* pchPanelID, IUIPanel* pParent) {
    return new CMagnifingScrollList(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
