// src: RTTI .?AVCDAC_UI_Violator@@ (client.dll): BSetProperty override (slot 26) and the two event handlers;
//      str "AcknowledgedViolators", "scripts/dac_acknowledged_violators.txt";
//      console command "dac_reset_violators" "Resets the state of all violators." (registered in client.dll:0x207b0)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_ui_violator.h"
#include "source2/client_steam_cloud_file.h"
#include "source2/panorama/dispatch_event.h"

using namespace panorama;

struct CCommandContext;
class CCommand;

// client.dll:0x2441b0
CDACViolatorManager* GetDACViolatorManager() {
    static CDACViolatorManager s_ViolatorManager;
    return &s_ViolatorManager;
}

// client.dll:0x2445e0, console command "dac_reset_violators"
void ResetAcknowledgedViolators(const CCommandContext& context, const CCommand& args) {
    CDACViolatorManager* pManager = GetDACViolatorManager();
    for (int i = 0; i < pManager->m_vecAcknowledged.Count(); ++i)
        g_pMemAlloc->Free((void*)pManager->m_vecAcknowledged[i]);
    pManager->m_vecAcknowledged.RemoveAll();
    pManager->SaveAcknowledged();
    DispatchEvent(DACViolatorManagerInitialized(), nullptr);
}

// client.dll:0x244750
bool CDACViolatorManager::OnAcknowledgeViolator(const char* pchName) {
    if (!IsAcknowledged(pchName)) {
        m_vecAcknowledged.AddToTail(CopyName(pchName));
        SaveAcknowledged();
    }
    return true;
}

// client.dll:0x2448e0
void CDACViolatorManager::SaveAcknowledged() {
    KeyValues kvAcknowledged(k_pszAcknowledgedViolatorsKey);
    for (int i = 0; i < m_vecAcknowledged.Count(); ++i)
        kvAcknowledged.AddInt(m_vecAcknowledged[i], 1);
    SaveKeyValuesToSteamRemoteStorage(k_pszAcknowledgedViolatorsFile, &kvAcknowledged);
}

// client.dll:0x244a20
bool CDAC_UI_Violator::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symName("name");

    if (symName.m_nId == s_symName.m_nId) {
        m_sName = pchValue;
        bool bAcknowledged = true;
        if (GetDACViolatorManager()->m_bLoaded)
            bAcknowledged = IsAcknowledged(m_sName.Get());
        m_pPanel->SetHasClass("Acknowledged", bAcknowledged);
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

// client.dll:0x244b70
bool CDAC_UI_Violator::OnAcknowledgeViolator(const char* pchName) {
    if (strcmp(pchName, m_sName.Get()) != 0)
        return false;
    m_pPanel->SetHasClass("Acknowledged", true);
    return true;
}

// client.dll:0x244bd0
bool CDAC_UI_Violator::OnViolatorManagerInitialized() {
    bool bAcknowledged = true;
    if (GetDACViolatorManager()->m_bLoaded)
        bAcknowledged = IsAcknowledged(m_sName.Get());
    m_pPanel->SetHasClass("Acknowledged", bAcknowledged);
    return true;
}
