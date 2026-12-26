// src: str ("usage: dac_equip_item <ItemID/Name> [Sub Slot]\n" @ 0xd34ca0,
//           "Unable to find item with the name or ID of %s\n" @ 0xd34cd0,
//           "Unable to find a loadout slot associated with item %s\n" @ 0xd34d00);
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log,
//           tier0.dll!V_atoi, tier0.dll!V_atoui64);
//      RTTI (.?AVCDACItemDefinition@@, .?AVCEconItemSchema@@).
// Reconstructed Source 2 server ConCommand handler CC_DAC_EquipItem (server.dll:0x1a4160, 362 B, 3 chunks).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_command_args.h"
#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern "C" __declspec(dllimport) uint64_t V_atoui64(const char* pStr);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                                       const char* pMessageFormat, ...);

// src: RTTI (.?AVCDACItemDefinition@@); disasm CEconItemDefinition::CEconItemDefinition (server.dll:0x9a56a0),
//      CEconItemDefinition::BInitFromKV (server.dll:0x9a7f80), CDACItemDefinition::BInitFromKV (server.dll:0x287150).
// Adds the DAC loadout slot (+0x1a0) to CEconItemDefinition.
class CDACItemDefinition : public CEconItemDefinition {
public:
    int32_t m_eGlobalLoadoutSlot;                 // +0x1a0 ("global_loadout_slot")
};
static_assert(offsetof(CDACItemDefinition, m_eGlobalLoadoutSlot) == 0x1a0, "CDACItemDefinition::m_eGlobalLoadoutSlot");

class CDACGameRules {
public:
    bool SetPlayerLoadoutItem(uint8_t unPlayerSlot, int32_t eLoadoutSlot, uint16_t unSubSlot,
                              uint32_t unDefIndex); // src: server.dll:0x1d3220
};

extern int g_nLogChannelDAC;        // src: server.dll:0x12701ec
extern CDACGameRules* g_pDACGameRules; // src: server.dll:0x12b5fc0

// src: public TF2 econ_item_system.h GetItemSchema()
static inline CEconItemSchema* GetItemSchema() {
    return ItemSystem()->GetItemSchema();
}

// src: guess - mirrors client.dll:0x1cef80_dac_show_reward.cpp FindItemDefinition
static const CEconItemDefinition* FindItemDefinition(CEconItemSchema* pSchema, const char* pszItem) {
    const int nItemID = V_atoi(pszItem);
    if (nItemID) {
        return pSchema->GetItemDefinition(nItemID, true);
    }
    return pSchema->GetMutableItemDefinitionByName(pszItem);
}

// src: guess - mirrors client.dll:0x1cef80_dac_show_reward.cpp FindItemDefinitionForCommand
static const CEconItemDefinition* FindItemDefinitionForCommand(const char* pszItem) {
    const CEconItemDefinition* pItemDef = FindItemDefinition(GetItemSchema(), pszItem);
    if (!pItemDef) {
        const uint64_t ulItemID = V_atoui64(pszItem);
        pItemDef = GetItemSchema()->GetItemDefinition(static_cast<uint32_t>(ulItemID), false);
        if (!pItemDef) {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannelDAC, LS_WARNING)) {
                LoggingSystem_Log(g_nLogChannelDAC, LS_WARNING,
                                  "Unable to find item with the name or ID of %s\n", pszItem);
            }
        }
    }
    return pItemDef;
}

void CC_DAC_EquipItem(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelDAC, LS_WARNING)) {
            LoggingSystem_Log(g_nLogChannelDAC, LS_WARNING,
                              "usage: dac_equip_item <ItemID/Name> [Sub Slot]\n");
        }
        return;
    }

    const char* pszItemArg = args[1];
    uint16_t unSubSlot = (args.ArgC() > 2) ? static_cast<uint16_t>(V_atoi(args[2])) : 0;
    uint8_t unPlayerSlot = (args.ArgC() > 3) ? static_cast<uint8_t>(V_atoi(args[3])) : 1;

    const CEconItemDefinition* pItemDef = FindItemDefinitionForCommand(pszItemArg);
    if (!pItemDef) {
        return;
    }

    const CDACItemDefinition* pDACDef = static_cast<const CDACItemDefinition*>(pItemDef);
    int32_t eLoadoutSlot = pDACDef->m_eGlobalLoadoutSlot;
    if (eLoadoutSlot == 0) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelDAC, LS_WARNING)) {
            LoggingSystem_Log(g_nLogChannelDAC, LS_WARNING,
                              "Unable to find a loadout slot associated with item %s\n", pszItemArg);
        }
        return;
    }

    g_pDACGameRules->SetPlayerLoadoutItem(unPlayerSlot, eLoadoutSlot, unSubSlot, pDACDef->m_nDefIndex);
}
