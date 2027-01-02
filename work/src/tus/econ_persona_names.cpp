// src: RTTI CEconItemDescription slot 1, str "CEconItemDescription::YieldingCacheDescriptionData()"
#include "source2/client_inventory_manager.h"
#include "source2/econ_item_description.h"
#include "source2/tier0/vprof.h"

void CEconItemDescription::YieldingCacheDescriptionData(const CLocalizationProvider* pLocalizationProvider,
                                                       const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::YieldingCacheDescriptionData()", "Econ Description");

    m_vecPersonaNames.Purge();
    m_vecAccountIDs.Purge();

    CSteamAccountIDAttributeCollector collector;
    pEconItem->IterateAttributes(&collector);
    for (int i = 0; i < collector.m_vecAccountIDs.Count(); ++i)
        CachePersonaName(pLocalizationProvider, collector.m_vecAccountIDs[i]);
}

void CEconItemDescription::CachePersonaName(const CLocalizationProvider*, uint32_t unAccountID) {
    if (!unAccountID)
        return;

    CInventoryManager* inventory = &g_InventoryManager;
    const char* name = inventory->PersonaName_Get(unAccountID);
    if (!name)
        return;

    steam_account_persona_name_t& entry = m_vecPersonaNames[m_vecPersonaNames.AddToTail()];
    entry.unAccountID = unAccountID;
    entry.loc_sPersonaName = name;
}
