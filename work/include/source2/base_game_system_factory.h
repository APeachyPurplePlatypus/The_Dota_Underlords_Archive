#pragma once

class IGameSystem;

// src: RTTI CBaseGameSystemFactory. InitAllSystems walks the +8 link
// and logs the +16 factory name (host.dll 0x1e87b2 and 0x1e898c).
class CBaseGameSystemFactory {
public:
    // src: RTTI CHLTVDirector factory vtable server.dll:0xf315b8. The first
    // three entries forward to IGameSystem slots 0, 1 and 2 respectively.
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();
    virtual IGameSystem* CreateGameSystem(); // slot 3
    virtual void DestroyGameSystem(IGameSystem* pSystem); // slot 4

    virtual void v5();
    // src: guess - signed initialization order at slot 6 (host.dll 0x1ea176).
    virtual int GetPriority() const;

    CBaseGameSystemFactory* m_pNext; // +0x08
    const char* m_pName;              // +0x10
};

// src: guess - host.dll 0x1e87a2 stores the factory and 0x1e87ad clears its flag.
struct GameSystemEntry {
    CBaseGameSystemFactory* m_pFactory;
    bool m_bInitialized;
};
static_assert(sizeof(GameSystemEntry) == 16, "Factory vector stride");

// guess: name. An active system; server.dll:0x3d9e00 goes through them in 0x10-byte steps
struct ActiveGameSystem_t {
    IGameSystem* m_pSystem; // +0x00
    int m_nPriority;        // +0x08 guess
};
static_assert(sizeof(ActiveGameSystem_t) == 16, "ActiveGameSystem_t size");
