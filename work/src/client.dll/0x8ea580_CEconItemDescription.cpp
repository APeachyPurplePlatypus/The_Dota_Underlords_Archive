// src: RTTI .?AVCEconItemDescription@@ (client.dll:0xeba2a0), str "CEconItemDescription::Generate_ItemUsedBy()" @ 0xeb0970,
//      "Econ Description" @ 0xeb0618; names of the other two: public TF2 econ_item_description.h.
//   AddEmptyDescLine (0x8f1ce0, 54 B), Generate_ItemUsedBy (0x8ea580, 104 B), LocalizedAddDescLine (0x8f1d20, 132 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_description.h"
#include "source2/loopmodegame.h"

extern const char g_szEmptyDescLine[]; // src: client.dll:0xd296f0

// client.dll:0x8f1ce0 (54 B)
void CEconItemDescription::AddEmptyDescLine(CUtlVector<econ_item_description_line_t>* pvecDescLines) {
    if (m_unLineCount > 0) {
        AddDescLine(g_szEmptyDescLine, ATTRIB_COL_NEUTRAL, kDescLineFlag_Empty, pvecDescLines, g_unDefaultDescSortKey);
    }
}

// client.dll:0x8ea580 (104 B)
void CEconItemDescription::Generate_ItemUsedBy(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    if (g_VProfCurrentProfile.m_nEnabled != 0) {
        g_VProfCurrentProfile.EnterScope("CEconItemDescription::Generate_ItemUsedBy()", 0, "Econ Description", false, 4);
        pEconItem->GetItemDefinition();
        g_VProfCurrentProfile.ExitScope();
    } else {
        pEconItem->GetItemDefinition();
    }
}

// client.dll:0x8f1d20 (132 B)
void CEconItemDescription::LocalizedAddDescLine(const CLocalizationProvider* pLocalizationProvider, const char* pLocalizationToken,
                                                attrib_colors_t eColor, uint32_t unMetaType,
                                                CUtlVector<econ_item_description_line_t>* pvecDescLines, uint32_t unDefIndex) {
    const char* pszText = pLocalizationProvider->Find(pLocalizationToken);
    if (pszText) {
        AddDescLine(pszText, eColor, unMetaType, pvecDescLines, unDefIndex);
    } else if (pLocalizationToken && pLocalizationToken[0] != '#') {
        AddDescLine(pLocalizationToken, eColor, unMetaType, pvecDescLines, unDefIndex);
    }
}
