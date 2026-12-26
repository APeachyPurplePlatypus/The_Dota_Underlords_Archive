// src: RTTI (.?AVCPanoramaUIClient@@ in client.dll:0x07bd70, 0x07bdb0, 0x07bdf0)
// Reconstructed CPanoramaUIClient::Disconnect, QueryInterface, and Shutdown.

#include "../../include/source2/client_panorama_ui_client.h"

void CPanoramaUIClient::Disconnect() {
    OnDisconnectSubsystems();
    DisconnectTier1Libraries(m_pTier1Context, m_nTier1Count);
    while (m_nSchemaRefCount > 0) {
        DisconnectSchemaModule();
        --m_nSchemaRefCount;
    }
    DisconnectTier0Libraries();
}

void* CPanoramaUIClient::QueryInterface(const char* pszInterfaceName) {
    if (_V_strncmp(pszInterfaceName, "PanoramaUIClient001", 20) == 0) {
        return this;
    }
    return nullptr;
}

void CPanoramaUIClient::Shutdown() {
    OnDisconnectSubsystems();
    if (g_pPanoramaCVar) {
        ConVar_Unregister();
    }
}
