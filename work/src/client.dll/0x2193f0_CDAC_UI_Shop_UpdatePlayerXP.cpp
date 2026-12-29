#include "source2/client_ui_shop.h"
#include "source2/client_ui_main.h"
#include "source2/client_game_rules.h"
#include "source2/dac_game_constants.h"
#include "source2/panorama/circular_progress_bar.h"
#include <math.h>

static void SetXPValue(panorama::CPanel2D* panel, float value) {
    auto* bar = static_cast<panorama::CCircularProgressBar*>(panel);
    if (value != bar->m_flValue) {
        bar->m_flValue = value;
        bar->UpdateClip();
    }
}

// src: guess - client.dll:0x2193f0 updates the shop XP graph and level-up button.
void CDAC_UI_Shop::UpdatePlayerXP() {
    const CMsgPublicPlayerState* player = GetLocalPlayerState();
    if (player->level() >= CDACGameConstants::Get()->m_vecPlayerExperienceTable.Count()) {
        SetXPValue(m_pPlayerEXPGraph, player->xp());
        SetXPValue(m_pPlayerEXPGraphPreview, 0.0f);
        return;
    }

    const int xpPerPurchase = CDACGameConstants::Get()->m_nExperiencePurchaseAmount;
    const int goldPerPurchase = CDACGameConstants::Get()->m_nExperiencePurchaseGoldCost;
    bool canAffordLevelUp = false;
    if (xpPerPurchase > 0) {
        const int xpNeeded = player->next_level_xp() - player->xp();
        const int purchases = static_cast<int>(ceilf(static_cast<float>(xpNeeded) / xpPerPurchase));
        canAffordLevelUp = player->gold() >= purchases * goldPerPurchase;
    }
    m_pLevelUpButton->m_pPanel->SetHasClass("CanAffordLevelUp", canAffordLevelUp);

    const int xpAfterPurchase = player->xp() + xpPerPurchase;
    const bool willLevelUp = player->next_level_xp() <= xpAfterPurchase
        && player->level() < CDACGameConstants::Get()->m_vecPlayerExperienceTable.Count();
    m_pLevelUpButton->m_pPanel->SetHasClass("WillLevelUp", willLevelUp);

    SetXPValue(m_pPlayerEXPGraph, player->xp());
    const bool condensed = g_pDACUIMain->m_bCondensedLayout;
    const bool showPurchasePreview = m_bUnk188 || condensed;
    if (!showPurchasePreview) {
        SetXPValue(m_pPlayerEXPGraph, player->xp());
        SetXPValue(m_pPlayerEXPGraphPreview, 0.0f);
        return;
    }

    const int previewXP = player->next_level_xp() < xpAfterPurchase ? player->next_level_xp() : xpAfterPurchase;
    SetXPValue(m_pPlayerEXPGraphPreview, previewXP);
    if (willLevelUp && canAffordLevelUp && !condensed)
        SetXPValue(m_pPlayerEXPGraph, player->next_level_xp());
}
