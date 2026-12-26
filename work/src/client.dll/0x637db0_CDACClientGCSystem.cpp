// src: RTTI (.?AVCDACClientGCSystem@@, .?AVCGCClientSystem@@, .?AVIMobileEventListener@@,
//            .?AVISharedObjectListener@GCSDK@@ in client.dll)
//      str "Client received destruction of lobby %llu while connected to lobby %llu\n" @ 0xe35100,
//          "Lobby %llu for Match %llu destroyed\n" @ 0xe35150
//      imp steam_api64.dll!SteamInternal_ContextInit,
//          tier0.dll!UnregisterAssertionFailureListener,
//          tier0.dll!UnregisterMobileEventListener,
//          tier0.dll!Msg, tier0.dll!Warning
// Reconstructed Source 2 CDACClientGCSystem methods (client.dll, 3 roots / 7 RVAs / +562 B):
//   GetSteamUniverse (0x637db0, 97 B),
//   Shutdown (0x643e40, 80 B),
//   SODestroyed (0x644210, 5-chunk 385 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_gcsystem.h"

// client.dll:0x637db0 (97 B)
int32_t CDACClientGCSystem::GetSteamUniverse() {
    if (g_nDacCachedUniverse == 0) {
        if (DacGCSteamUtils()) {
            g_nDacCachedUniverse = DacGCSteamUtils()->GetConnectedUniverse();
        }
    }
    return (g_nDacCachedUniverse == 0) ? 4 : g_nDacCachedUniverse;
}

// client.dll:0x643e40 (80 B)
void CDACClientGCSystem::Shutdown() {
    if (g_bDacAssertListenerRegistered) {
        UnregisterAssertionFailureListener(&g_DacAssertListener);
        g_bDacAssertListenerRegistered = false;
    }
    CleanupDACState();
    m_GCClient.Uninit();
    UnregisterMobileEventListener(static_cast<IMobileEventListener*>(this));
}

// client.dll:0x644210 (5-chunk CHAININFO 385 B)
void CDACClientGCSystem::SODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pSharedObject, int32_t eEvent) {
    IDacGCSharedObject* pObject = const_cast<IDacGCSharedObject*>(static_cast<const IDacGCSharedObject*>(pSharedObject));
    (void)owner;
    (void)eEvent;
    switch (pObject->GetTypeID()) {
    case 1:
        OnItemCacheChanged();
        break;
    case 101:
        OnLobbyDestroyed(pObject);
        break;
    case 104:
        OnTourneyDestroyed(pObject);
        break;
    default:
        break;
    }
}
