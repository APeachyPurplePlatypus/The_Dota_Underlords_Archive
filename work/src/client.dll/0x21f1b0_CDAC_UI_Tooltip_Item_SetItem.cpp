#include "source2/dac_client_player_lookup.h"
#include "source2/dac_game_constants.h"
#include "source2/dac_ability_data.h"
#include "source2/dac_game_manager.h"
#include "source2/client_ui_dac_tooltips.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/tier1/fmtstr.h"

// src: guess - client.dll:0x21f1b0 fills the item tooltip for a given prestige level.
void CDAC_UI_Tooltip_Item::SetItem(int itemID, int prestigeOverride)
{
    const DACItemDef* item = g_pDACGameManager->FindItemDefinition(itemID);
    if (!item)
        return;

    const auto tooltipSlot = [] {
        PlayerSlot_t slot;
        slot.m_nSlot = g_DACClientSimulation.m_nUnkc09;
        if (!slot.m_nSlot)
            slot = GetLocalPlayerSlot();
        constexpr uint8_t firstPlayerSlot = 1;
        if (!slot.m_nSlot)
            slot.m_nSlot = firstPlayerSlot;
        return slot;
    };

    const auto playerState = [](PlayerSlot_t slot) {
        const int index = g_mapDACPublicPlayerStates.Find(slot);
        return index != g_mapDACPublicPlayerStates.kInvalidIndex ? g_mapDACPublicPlayerStates[index] : nullptr;
    };

    int prestige = 0;
    if (prestigeOverride >= 0)
        prestige = prestigeOverride;
    else if (g_pDACUIHud && g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Streetfight &&
             playerState(tooltipSlot()) && playerState(tooltipSlot())->is_human_player())
        prestige = CDACGameConstants::Get()->m_unPrestigeLevel;

    if (prestige > 0)
        SetDialogVariableLocString("item_name", CFmtStr("%s_%d", item->m_pszDisplayName, prestige));
    else
        SetDialogVariableLocString("item_name", item->m_pszDisplayName);
    SwitchClass("Prestige", CFmtStr("Prestige%d", prestige));
    SetDialogVariable("prestige", prestige);
    SetDialogVariableLocString("rank", "");

    SetTooltipVariables(this, item->m_pKVData, prestige);
    if (item->m_pszUnitName) {
        const DACUnitDef* unit = g_pDACGameManager->FindUnitDefinitionByName(item->m_pszUnitName);
        if (unit) {
            for (const char* name : unit->m_vecAbilities) {
                const auto* ability = g_pDACGameManager->FindAbilityDefinitionByName(name);
                SetTooltipVariables(this, ability->m_pKVData, prestige);
            }
        }
    }

    SetDialogVariableLocString("item_description", item->m_pszDescription);
    CUtlString lore(CFmtStr("%s_lore", item->m_pszDisplayName).Get());
    if (g_pLocalize->FindAndFormatToken(lore)) {
        AddClass("LoreVisible");
        SetDialogVariableLocString("item_lore", lore);
    } else {
        m_pPanel->RemoveClass("LoreVisible");
    }

    SwitchClass("ItemTier", CFmtStr("Tier%d", item->m_nTier));
    SetDialogVariable("item_tier", item->m_nTier);
    m_pPanel->SetHasClass("HasGems", false);

    switch (item->m_eType) {
    case EDACItemType_Equipment_Offensive:
        SwitchClass("ItemType", "ItemTypeEquipOffensive");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_offensive");
        break;
    case EDACItemType_Equipment_Defensive:
        SwitchClass("ItemType", "ItemTypeEquipDefensive");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_defensive");
        break;
    case EDACItemType_Equipment_Support:
        SwitchClass("ItemType", "ItemTypeEquipSupport");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_support");
        break;
    case EDACItemType_Global:
        SwitchClass("ItemType", "ItemTypeGlobal");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_global");
        break;
    case EDACItemType_Placeable:
        SwitchClass("ItemType", "ItemTypePlaceable");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_placeable");
        break;
    case EDACItemType_Equipment_Hat:
        SwitchClass("ItemType", "ItemTypeEquipHat");
        SetDialogVariableLocString("item_type", "#dac_item_tooltip_item_type_hat");
        break;
    }
}
