// FUN_001d5d50; src: str "rank", "tier", "unit_id", "entindex"; plain function wrapped in a std::function by
//      client.dll:0x1d64e2 and handed to a child sort. Area game.
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two unit panels by descending "rank", then "tier", then "unit_id", then "entindex".
int SortPanelsByRankTierUnit(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("rank", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("rank", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("rank", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("rank", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("tier", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("tier", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("tier", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("tier", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("unit_id", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("unit_id", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("unit_id", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("unit_id", 0) ? 1 : -1;
    return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("entindex", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("entindex", 0) ? 1 : -1;
}
