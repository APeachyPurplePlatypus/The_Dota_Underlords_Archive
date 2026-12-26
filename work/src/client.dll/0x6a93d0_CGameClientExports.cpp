// src: RTTI (.?AVCGameClientExports@@ in client.dll:0x6a93d0)
// Reconstructed CGameClientExports::Disconnect.

#include "../../include/source2/client_game_client_exports.h"

void CGameClientExports::Disconnect() {
    GameClientExports_BaseDisconnect(this);
    GameClientExports_DisconnectConVars(m_pConVarList, m_nConVarTag);
    while (m_nSchemaRefCount > 0) {
        GameClientExports_DisconnectSchemaModule();
        --m_nSchemaRefCount;
    }
    GameClientExports_DisconnectTier1();
}
