// FUN_001bfee0; src: str "UnitCost", "UnitID"; RTTI std::_Func_impl_no_alloc<int (__cdecl *)(panorama::IUIPanelClient *,
//      panorama::IUIPanelClient *), int, ...> (wrapped in a std::function by the heropedia popup code at 0x1c080e,
//      which hands it to a child sort)
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two unit panels by their "UnitCost" attribute, then by "UnitID".
int SortPanelsByUnitCost(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    int nResult;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("UnitCost", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("UnitCost", 0))
        nResult = static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("UnitCost", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("UnitCost", 0) ? 1 : -1;
    else
        nResult = static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("UnitID", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("UnitID", 0) ? 1 : -1;
    return nResult;
}
