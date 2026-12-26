// src: str "dac_show_reward", "dac_show_reward_range" (console commands; the second one is registered by client.dll:0x18dc4)
#include "source2/client_command_args.h"
#include "source2/econ_item_def.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_view_styles.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);          // tier0
__declspec(dllimport) int V_atoi(const char* pStr);             // tier0
__declspec(dllimport) uint64_t V_atoui64(const char* pStr);     // tier0
}

// guess: name. Opens the reward popup for one item definition.
extern void ShowRewardPopup(int nItemDefIndex, bool bCanEquip); // src: client.dll:0x1ceb20

// guess: name. The item definition with this index or, when the text is not a number, with this name.
static const CEconItemDefinition* FindItemDefinition(CEconItemSchema* pSchema, const char* pszItem) {
    const int nItemID = V_atoi(pszItem);
    if (nItemID)
        return pSchema->GetItemDefinition(nItemID, true);
    return pSchema->GetMutableItemDefinitionByName(pszItem);
}

// guess: name. The same, with a second look for an id of any size and a message when there is no such item.
static const CEconItemDefinition* FindItemDefinitionForCommand(const char* pszItem) {
    const CEconItemDefinition* pItemDef = FindItemDefinition(GetItemSchema(), pszItem);
    if (!pItemDef) {
        const uint64_t ulItemID = V_atoui64(pszItem);
        pItemDef = GetItemSchema()->GetItemDefinition(static_cast<uint32_t>(ulItemID), false);
        if (!pItemDef)
            Msg("Unable to find item with the name or ID of %s\n", pszItem);
    }
    return pItemDef;
}

// client.dll:0x1cef80; guess: name (from the command)
void CC_dac_show_reward(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        Msg("usage: dac_show_reward <ItemID/Name> [can equip]\n");
        return;
    }
    const CEconItemDefinition* pItemDef = FindItemDefinitionForCommand(args[1]);
    if (!pItemDef)
        return;
    const bool bCanEquip = args.ArgC() < 3 ? true : V_atoi(args[2]) != 0;
    ShowRewardPopup(pItemDef->m_nDefIndex, bCanEquip);
}

// client.dll:0x1cf070; guess: name (from the command)
void CC_dac_show_reward_range(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 1) {
        Msg("usage: dac_show_reward <From ItemID /Name> <To ItemID/Name> [can equip] \n");
        return;
    }
    const CEconItemDefinition* pFromDef = FindItemDefinitionForCommand(args[1]);
    if (!pFromDef)
        return;
    const CEconItemDefinition* pToDef = FindItemDefinitionForCommand(args[2]);
    if (!pToDef)
        return;
    const bool bCanEquip = args.ArgC() < 4 ? true : V_atoi(args[3]) != 0;
    for (uint32_t nItemID = pFromDef->m_nDefIndex; nItemID < pToDef->m_nDefIndex; ++nItemID) {
        if (GetItemSchema()->GetItemDefinition(nItemID, true))
            ShowRewardPopup(nItemID, bCanEquip);
    }
}
