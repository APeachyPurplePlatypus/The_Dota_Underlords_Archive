// FUN_00170f90; src: str "match_id", "combat_id", "combat_slot"; plain function wrapped in a std::function by
//      client.dll:0x171490 and handed to a child sort. Area game.
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two combat rows by "match_id", then "combat_id", then "combat_slot".
int SortPanelsByMatchCombatSlot(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("match_id", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("match_id", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("match_id", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("match_id", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_id", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_id", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_id", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_id", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_slot", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_slot", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("combat_slot", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("combat_slot", 0) ? 1 : -1;
    return 0;
}
