// FUN_001720d0; src: str "match_id", "is_header", "combat_id", "combat_slot"; RTTI std::_Func_impl_no_alloc<int (__cdecl *)
//      (panorama::IUIPanelClient *, panorama::IUIPanelClient *), int, ...> (wrapped in a std::function at 0x17312f and
//      handed to a child sort)
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two match-history rows by "match_id"; rows of one match by "combat_id" (unless one of them is the
// header row) and then by "combat_slot".
int SortPanelsByMatchAndCombat(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("match_id", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("match_id", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("match_id", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("match_id", 0) ? 1 : -1;
    if (!static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("is_header", 0) && !static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("is_header", 0) &&
        static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_id", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_id", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_id", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_id", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_slot", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_slot", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_slot", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_slot", 0) ? 1 : -1;
    return 0;
}
