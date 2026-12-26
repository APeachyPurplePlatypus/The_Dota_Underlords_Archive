// src: public TF2 econ_item_system.cpp (CEconItemSystem::ReloadWhitelist)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/convar.h"
#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"
#include "source2/filesystem.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

// src: public SDK shareddefs.h / util_shared.h
inline bool FStrEq(const char* sz1, const char* sz2) {
    return sz1 == sz2 || strcmp(sz1, sz2) == 0;
}

extern ConVar mp_tournament;           // server.dll:0x1276b50
extern ConVar mp_tournament_whitelist; // server.dll:0x128e260

// server.dll:0x9c0c70 (605 B)
void CEconItemSystem::ReloadWhitelist() {
    bool bDefault = true;
    bool bFoundFile = false;
    KeyValues kvWhitelist("item_whitelist");

    if (mp_tournament.GetBool()) {
        const char* pszWhitelistFile = mp_tournament_whitelist.GetString();
        bool bLoaded = pszWhitelistFile && kvWhitelist.LoadFromFile(filesystem, pszWhitelistFile);
        if (bLoaded) {
            // Allow for a default value for all items not listed
            bDefault = kvWhitelist.GetBool("unlisted_items_default_to");
            bFoundFile = true;
        } else if (pszWhitelistFile && pszWhitelistFile[0]) {
            Msg("Item Whitelist file '%s' could not be found. All items will be allowed.\n", pszWhitelistFile);
        }
    }

    // Now loop through all items and set the default
    auto& mapItemDefs = GetItemSchema()->m_mapItems;
    FOR_EACH_MAP_FAST(mapItemDefs, i) {
        mapItemDefs[i]->SetAllowedInMatch(bDefault);
    }

    // If we didn't find a whitelist file, we're done
    if (!bFoundFile) {
        return;
    }

    Msg("Parsing item whitelist (default: %s)\n", bDefault ? "allowed" : "disallowed");
    for (KeyValues* pKVItem = kvWhitelist.GetFirstSubKey(); pKVItem; pKVItem = pKVItem->GetNextKey()) {
        bool bAllow = pKVItem->GetBool();
        const char* pszItemName = pKVItem->GetName();
        if (pszItemName && pszItemName[0] && !FStrEq("unlisted_items_default_to", pszItemName)) {
            CEconItemDefinition* pItemDef = m_itemSchema.GetItemDefinitionByName(pszItemName);
            if (pItemDef) {
                pItemDef->SetAllowedInMatch(bAllow);
                Msg(" -> %s '%s'\n", bAllow ? "Allowing" : "Removing", pszItemName);
            } else {
                Warning(" -> Could not find an item definition named '%s'\n", pszItemName);
            }
        }
    }
    Msg("Finished.\n");
}
