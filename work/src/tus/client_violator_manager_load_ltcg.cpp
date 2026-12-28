// CDACViolatorManager::LoadAcknowledged, linked: the shipped code reads g_pUIEngine before it stores m_bLoaded, which needs the
// knowledge that nobody takes the address of the global. The plain object differs only there.
// src: str "AcknowledgedViolators"; name: guess
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_ui_violator.h"
#include "source2/client_steam_cloud_file.h"
#include "source2/panorama/dispatch_event.h"

// client.dll:0x244290
void CDACViolatorManager::LoadAcknowledged() {
    KeyValues kvAcknowledged(k_pszAcknowledgedViolatorsKey);
    CUtlBuffer bufFile(0, 0, CUtlBuffer::TEXT_BUFFER);
    if (ReadSteamRemoteStorageFile(bufFile, k_pszAcknowledgedViolatorsFile))
        kvAcknowledged.LoadFromBuffer("", bufFile);
    for (KeyValues* pName = kvAcknowledged.GetFirstSubKey(); pName; pName = pName->GetNextKey())
        m_vecAcknowledged.AddToTail(CopyName(pName->GetName()));
    m_bLoaded = true;
    panorama::DispatchEvent(DACViolatorManagerInitialized(), nullptr);
}
