// FUN_00156ed0; src: str "sortname"; RTTI std::_Func_impl_no_alloc<int (__cdecl *)(panorama::IUIPanelClient *,
//      panorama::IUIPanelClient *), int, panorama::IUIPanelClient *, panorama::IUIPanelClient *> (the function is
//      wrapped in a std::function by the CDAC_UI_Hud code at 0x1538dc, which hands it to a child sort)
#include <string.h>
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two child panels by their "sortname" attribute.
int SortPanelsBySortName(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    const char* pchLeft = static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("sortname", "");
    const char* pchRight = static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("sortname", "");
    return strcmp(pchLeft, pchRight);
}
