// src: str ("final_place" @ 0xd2d9a0, "health" @ 0xd2d998, "rank_tier" @ 0xd2da08,
//           "event_tier" @ 0xd2d9f8, "player_slot" @ 0xd2d9e8)
//      disasm client.dll:0x1f6f00 (463 B)

#include <stdint.h>

#include "source2/panorama/panel2d.h"

// src: str - scoreboard/player-list panel comparator (client.dll:0x1f6f00); guess: name
struct CPlayerPanelSortComparator {
    int Compare(panorama::CPanel2D* pLeft, panorama::CPanel2D* pRight) const {
        if (pLeft->m_pPanel->GetAttribute("final_place", 0) != pRight->m_pPanel->GetAttribute("final_place", 0))
            return pLeft->m_pPanel->GetAttribute("final_place", 0) > pRight->m_pPanel->GetAttribute("final_place", 0)
                       ? 1
                       : -1;
        if (pLeft->m_pPanel->GetAttribute("health", 0) != pRight->m_pPanel->GetAttribute("health", 0))
            return pLeft->m_pPanel->GetAttribute("health", 0) < pRight->m_pPanel->GetAttribute("health", 0) ? 1 : -1;
        if (pLeft->m_pPanel->GetAttribute("rank_tier", 0) != pRight->m_pPanel->GetAttribute("rank_tier", 0))
            return pLeft->m_pPanel->GetAttribute("rank_tier", 0) < pRight->m_pPanel->GetAttribute("rank_tier", 0)
                       ? 1
                       : -1;
        if (pLeft->m_pPanel->GetAttribute("event_tier", 0) != pRight->m_pPanel->GetAttribute("event_tier", 0))
            return pLeft->m_pPanel->GetAttribute("event_tier", 0) < pRight->m_pPanel->GetAttribute("event_tier", 0)
                       ? 1
                       : -1;
        return pLeft->m_pPanel->GetAttribute("player_slot", 0) > pRight->m_pPanel->GetAttribute("player_slot", 0)
                   ? 1
                   : -1;
    }
};

// Force emission of CPlayerPanelSortComparator::Compare
int ComparePlayerPanels(const CPlayerPanelSortComparator* pCmp, panorama::CPanel2D* pLeft, panorama::CPanel2D* pRight) {
    return pCmp->Compare(pLeft, pRight);
}
