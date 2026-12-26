// src: RTTI .?AVCDAC_UI_Shop@@ (handler registered by the constructor client.dll:0x211b00); str "DAC_UI.LevelUp"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_shop.h"
#include "source2/panorama/iuisoundsystem.h"

// client.dll:0x219810
bool CDAC_UI_Shop::OnPlayerLevelUp() {
    m_pLevelUpButton->m_pPanel->RemoveClass("WillLevelUp");
    m_pLevelUpText->m_pPanel->RemoveClass("LevelUpFlashText");
    m_pLevelUpText->GetParentClient()->m_pPanel->RemoveClass("LevelUp");

    // The styles without the two classes are applied first, so that adding the classes again restarts the animations.
    m_pLevelUpText->GetParentClient()->m_pPanel->ApplyStyles(false);
    m_pLevelUpText->m_pPanel->ApplyStyles(false);
    m_pLevelUpText->GetParentClient()->AddClass("LevelUp");
    m_pLevelUpText->AddClass("LevelUpFlashText");

    UpdatePlayerXP();
    UpdateLevelUpState();
    panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_UI.LevelUp", 2, 1.0f, 0.5f, 1.0f);
    return true;
}
