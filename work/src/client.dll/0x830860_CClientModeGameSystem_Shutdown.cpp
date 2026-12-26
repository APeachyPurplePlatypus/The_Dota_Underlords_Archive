// src: RTTI (.?AVCClientModeGameSystem@@ in client.dll:0x830860, 55 B)
// Reconstructed CClientModeGameSystem::Shutdown (guess name).

#include <stddef.h>
#include <stdint.h>

class IClientModeGameSystemHook {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void ShutdownHook() = 0; // slot 2 (+0x10)
};

class IClientModeShutdown {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void PostShutdown(); // slot 7 (+0x38)
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void PreShutdown();  // slot 30 (+0xf0)
};

class CClientModeGameSystemHookImpl;
extern CClientModeGameSystemHookImpl g_ClientModeGameSystemHook; // src: client.dll:0x107f380
extern IClientModeShutdown* g_pClientMode;                       // src: client.dll:0x1162128

class CClientModeGameSystem {
public:
    virtual void Shutdown(); // src: guess - calls hook slot 2 and client mode slots 30, 7 (client.dll:0x830860)
};

// src: guess - calls hook slot 2 (0x107f380) and client mode slots 30, 7 (0x1162128)
void CClientModeGameSystem::Shutdown() {
    reinterpret_cast<IClientModeGameSystemHook*>(&g_ClientModeGameSystemHook)->ShutdownHook();
    g_pClientMode->PreShutdown();
    g_pClientMode->PostShutdown();
}
