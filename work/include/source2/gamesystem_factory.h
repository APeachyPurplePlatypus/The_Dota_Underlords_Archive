#pragma once

class IGameSystem;

// src: RTTI - client.dll:0xe6cec8. Allocation needs a complete T, see entity_common.h.
template <typename T, typename TBase = T>
class CGameSystemReallocatingFactory {
public:
    // src: RTTI - client.dll:0xe6cec8, instructor factory slots 0..2 precede Create/Destroy.
    // src: guess - slot 0 initializes the instructors, slot 2 shuts them down.
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();

    virtual TBase* CreateGameSystem();
    virtual void DestroyGameSystem(IGameSystem* pSystem);
};
