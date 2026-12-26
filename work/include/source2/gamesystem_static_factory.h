#pragma once

class IGameSystem;

template <typename T, typename TBase>
class CGameSystemStaticFactory {
public:
    // src: RTTI CHLTVDirector factory vtable server.dll:0xf315b8. The first
    // three entries forward to IGameSystem slots 0, 1 and 2 respectively.
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();
    virtual IGameSystem* CreateGameSystem(); // slot 3
    virtual void DestroyGameSystem();        // slot 4

    void* m_pNext;           // +0x08
    const char* m_pName;     // +0x10
    TBase* m_pStaticSystem;  // +0x18
};
