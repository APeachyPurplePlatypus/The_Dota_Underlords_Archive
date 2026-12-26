// src: public TF2 econ_item_system.cpp; the command is registered at server.dll:0x08a030 ("item_show_whitelistable_definitions")
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"
#include "source2/econ_item_tools.h" // item_definition_index_t

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

struct CCommandContext;
struct CCommand;

// server.dll:0x9c0ed0 (192 B)
void item_show_whitelistable_definitions(const CCommandContext& context, const CCommand& args) {
    Msg("Available item definitions for whitelisting:\n");

    auto& mapItemDefs = ItemSystem()->GetItemSchema()->m_mapItems;
    FOR_EACH_MAP_FAST(mapItemDefs, i) {
        const CEconItemDefinition* pItemDef = mapItemDefs[i];
        if (pItemDef && pItemDef->m_bEnabled && !pItemDef->IsHidden() && !pItemDef->IsBaseItem()) {
            Msg("   %d: '%s'\n", pItemDef->GetDefinitionIndex().m_nValue, pItemDef->GetDefinitionName());
        }
    }
}
