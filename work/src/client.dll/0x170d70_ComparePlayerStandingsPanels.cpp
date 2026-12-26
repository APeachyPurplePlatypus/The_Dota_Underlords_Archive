// src: str "final_place" @ 0xd2d9a0, "health" @ 0xd2d998, "rank_tier" @ 0xd2da08,
//      "event_tier" @ 0xd2d9f8, "player_slot" @ 0xd2d9e8; client.dll:0x170d70 (534 B).
// src: guess - ComparePlayerStandingsPanels: sorts player scoreboard panels by final_place,
//      health, rank_tier, event_tier, and player_slot attributes.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

int ComparePlayerStandingsPanels(panorama::CPanel2D* pA, panorama::CPanel2D* pB) {
    if (pA->m_pPanel->GetAttribute("final_place", 0) != pB->m_pPanel->GetAttribute("final_place", 0)) {
        return pA->m_pPanel->GetAttribute("final_place", 0) > pB->m_pPanel->GetAttribute("final_place", 0) ? 1 : -1;
    }
    if (pA->m_pPanel->GetAttribute("health", 0) != pB->m_pPanel->GetAttribute("health", 0)) {
        return pA->m_pPanel->GetAttribute("health", 0) < pB->m_pPanel->GetAttribute("health", 0) ? 1 : -1;
    }
    if (pA->m_pPanel->GetAttribute("rank_tier", 0) != pB->m_pPanel->GetAttribute("rank_tier", 0)) {
        return pA->m_pPanel->GetAttribute("rank_tier", 0) < pB->m_pPanel->GetAttribute("rank_tier", 0) ? 1 : -1;
    }
    if (pA->m_pPanel->GetAttribute("event_tier", 0) != pB->m_pPanel->GetAttribute("event_tier", 0)) {
        return pA->m_pPanel->GetAttribute("event_tier", 0) < pB->m_pPanel->GetAttribute("event_tier", 0) ? 1 : -1;
    }
    if (pA->m_pPanel->GetAttribute("player_slot", 0) != pB->m_pPanel->GetAttribute("player_slot", 0)) {
        return pA->m_pPanel->GetAttribute("player_slot", 0) > pB->m_pPanel->GetAttribute("player_slot", 0) ? 1 : -1;
    }
    return 0;
}
