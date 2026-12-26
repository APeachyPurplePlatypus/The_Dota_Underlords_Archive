// src: disasm client.dll:0x7faf90 (32 B, Track B rebind)
#include <stdint.h>

struct CClientPersistentStateMgr {
    void Shutdown(); // src: client.dll:0x7f8c90
    void Reset();    // src: client.dll:0x7f8a50
};

extern CClientPersistentStateMgr g_ClientPersistentStateMgr; // src: client.dll:0x10b95c0

void ClientPersistentState_ShutdownAndReset() {
    g_ClientPersistentStateMgr.Shutdown();
    g_ClientPersistentStateMgr.Reset();
}
