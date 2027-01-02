// src: RTTI CEconItemDescription slot 20, str "CEconItemDescription::Generate_ItemOwnedCount()"
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_inventory_manager.h"
#include "source2/econ_item_description.h"
#include "source2/loopmodegame.h"

static inline CInventoryManager* LocalInventoryManager() { return &g_InventoryManager; }

static bool IsDifferentItem(const CEconAttrItemID& other, const CEconAttrItemID& item) {
    return item.m_ulID != other.m_ulID;
}

void CEconItemDescription::Generate_ItemOwnedCount(const CLocalizationProvider* pLocalizationProvider,
                                                   const IEconItemInterface* pEconItem) {
    const int nProfile = g_VProfCurrentProfile.m_nEnabled;
    if (nProfile) {
        g_VProfCurrentProfile.EnterScope("CEconItemDescription::Generate_ItemOwnedCount()", 0, "Econ Description", false, 4);
    }

    CPlayerInventory* pInventory = LocalInventoryManager()->FindInventoryForAccount(pEconItem->GetAccountID(), true);
    if (pInventory) {
        const uint32_t unDefIndex = pEconItem->GetItemDefinition() ? pEconItem->GetItemDefinition()->m_nDefIndex : 0;
        const int nItems = pInventory->m_aInventoryItems.Count();
        uint32_t unOwned = 1;
        const int nQuality = pEconItem->GetQuality();
        for (int i = 0; i < nItems; ++i) {
            const CEconItemView* pOther = pInventory->m_aInventoryItems[i];
            if (pOther && IsDifferentItem(pOther->GetItemID(), pEconItem->GetID()) &&
                unDefIndex == pOther->m_iItemDefinitionIndex && pOther->m_iEntityQuality == nQuality) {
                ++unOwned;
            }
        }

        if (unOwned > 1) {
            const char* pszFormat = pLocalizationProvider->Find("Econ_Description_MultipleOwned");
            AddDescLine(CConstructLocalizedString(pLocalizationProvider, pszFormat, unOwned),
                        ATTRIB_COL_NEUTRAL, kDescLineFlag_Misc, nullptr, g_unDefaultDescSortKey);
        }
    }

    if (nProfile) {
        g_VProfCurrentProfile.ExitScope();
    }
}
