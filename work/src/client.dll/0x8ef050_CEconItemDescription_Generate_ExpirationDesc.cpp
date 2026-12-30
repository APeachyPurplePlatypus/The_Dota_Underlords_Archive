// src: RTTI .?AVCEconItemDescription@@ (client.dll:0xeba2a0, slot 22), str "CEconItemDescription::Generate_ExpirationDesc()" @ 0xeb0c48;
//      public TF2 econ_item_description.cpp.
//   CEconItemDescription::Generate_ExpirationDesc (client.dll:0x8ef050, 1058 B).

#define SOURCE2_NO_GLOBAL_NEW
#define CLIENT_DLL
#include "source2/econ_item_description.h"
#include "source2/econ_item_tools.h"
#include "source2/tier0/vprof.h"

inline const CEconItemRarityDefinition* CEconItemSchema::GetRarityDefinition(int nRarity) const {
    int iIndex = m_mapRarities.Find(nRarity);
    if (m_mapRarities.IsValidIndex(iIndex)) {
        return &m_mapRarities[iIndex];
    }
    return nullptr;
}

// client.dll:0x8ef050 (1058 B)
void CEconItemDescription::Generate_ExpirationDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_ExpirationDesc()", "Econ Description");

    const CEconItemDefinition* pItemDef = pEconItem->GetItemDefinition();
    if (!pItemDef) {
        return;
    }

    uint32_t rtItemDefExpiration = pItemDef->GetExpirationDate();

    static CSchemaAttributeDefHandle pAttrDef_ExpirationDate("expiration date");
    uint32_t rtAttrExpiration = 0;
    FindAttribute(pEconItem, pAttrDef_ExpirationDate, &rtAttrExpiration);

    uint32_t rtExpiration = (rtItemDefExpiration > rtAttrExpiration) ? rtItemDefExpiration : rtAttrExpiration;
    if (rtExpiration == 0) {
        return;
    }

    AddEmptyDescLine(nullptr);

    const CEconItemRarityDefinition* pRarity = GetItemSchema()->GetRarityDefinition(pItemDef->GetRarity());
    bool bIsSeasonal = (pRarity && pRarity->GetAttribColor() == 19);
    const char* pszLocToken = !bIsSeasonal ? "#Attrib_ExpirationDate" : "#Attrib_SeasonalExpirationDate";

    if (pItemDef->m_pTool) {
        static const char* const s_pszUsableTools[] = {
            "compendium",
            "event_points",
            "victory_prediction",
        };
        const char* pszToolType = pItemDef->m_pTool->m_pszTypeName.String();
        for (uint32_t i = 0; i < 3; ++i) {
            if (V_stricmp_fast(pszToolType, s_pszUsableTools[i]) == 0) {
                pszLocToken = "#Attrib_ExpirationDate_Usable";
                break;
            }
        }
    }

    AddDescLine(CConstructLocalizedString(pLocalizationProvider, pLocalizationProvider->Find(pszLocToken),
                                          CLocalizedRTime32(rtExpiration, false, pLocalizationProvider)),
                ATTRIB_COL_NEGATIVE, kDescLineFlag_Misc, nullptr, g_unDefaultDescSortKey);
}
