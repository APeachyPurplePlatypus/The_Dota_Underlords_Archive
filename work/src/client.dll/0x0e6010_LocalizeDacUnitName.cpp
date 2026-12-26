// src: str "dac_unit_name" (localization argument registered by client.dll:0x0e5b70 with this function)
#include <stdlib.h>

#include "source2/client_game_rules.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuilocalization.h"

// client.dll:0x0e6010; guess: name
const char* LocalizeDacUnitName(const CUtlString& strUnitID) {
    if (g_pGameRules) {
        int nUnitID = atoi(strUnitID.Get());
        const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
        if (pUnitDef) {
            const char* pszName = g_pUIEngine->UILocalize()->FindToken(pUnitDef->m_strDisplayName.Get());
            if (pszName)
                return pszName;
        }
    }
    return "";
}
