// src: client.dll:0x2190b0, str "LevelBarCostIncrementGap"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_shop.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/fmtstr.h"
#include "source2/client_game_rules.h"
#include "source2/dac_game_constants.h"
#include <math.h>

void CDAC_UI_Shop::UpdateLevelUpState() {
    const CMsgPublicPlayerState* player = GetLocalPlayerState();
    constexpr float fullCircle = 360.0f;
    int dividerCount = 0;
    float degreesPerPurchase = 0.0f;
    if (CDACGameConstants::Get()->m_nExperiencePurchaseAmount &&
        player->level() < CDACGameConstants::Get()->m_vecPlayerExperienceTable.Count()) {
        const float purchases = static_cast<float>(player->next_level_xp()) /
                                CDACGameConstants::Get()->m_nExperiencePurchaseAmount;
        dividerCount = static_cast<int>(ceilf(purchases));
        degreesPerPurchase = fullCircle / dividerCount;
    }

    const float currentAngle = static_cast<float>(player->xp()) / player->next_level_xp() * fullCircle;
    int index = 0;
    float angle;
    do {
        panorama::CPanel2D* divider = m_pPlayerXPDividers->GetChild(index);
        if (!divider) {
            divider = new panorama::CPanel2D(m_pPlayerXPDividers, CFmtStr("XP%dIncrementDivider", index));
            divider->m_pPanel->LoadLayoutSnippet("LevelBarCostIncrementGap");
            m_vecXPDividers.AddToTail(divider);
        }
        angle = currentAngle + index * degreesPerPurchase;
        divider->m_pPanel->AccessIUIStyleDirty()->SetRotation(angle);
        ++index;
    } while (index < dividerCount && angle <= fullCircle);

    for (int i = 0; i < m_vecXPDividers.Count(); ++i)
        m_vecXPDividers[i]->m_pPanel->AccessIUIStyleDirty()->SetVisible(i < dividerCount);
}
