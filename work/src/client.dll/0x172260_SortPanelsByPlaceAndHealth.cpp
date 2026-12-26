// FUN_00172260; src: str "final_place", "health", "lobby_team", "is_header", "player_slot"; plain function wrapped in
//      a std::function by client.dll:0x17316d and handed to a child sort. Area game.
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two scoreboard rows by "final_place", then by descending "health", "lobby_team", header rows
// first, then "player_slot".
int SortPanelsByPlaceAndHealth(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("final_place", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("final_place", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("final_place", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("final_place", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("health", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("health", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("health", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("health", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("lobby_team", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("lobby_team", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("lobby_team", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("lobby_team", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("is_header", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("is_header", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("is_header", 0) < static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("is_header", 0) ? 1 : -1;
    if (static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("player_slot", 0) != static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("player_slot", 0))
        return static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("player_slot", 0) > static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("player_slot", 0) ? 1 : -1;
    return 0;
}
