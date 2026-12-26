// src: RTTI CPhysicsGameSystem, vtable of its IPhysicsWorldEventListener base, slot 0. guess: all names of the notification.
#define CLIENT_DLL
#include "../../include/source2/interfaces/iapplication.h"
#include "../../include/source2/physics_game_system.h"

class IWorldFlagReceiver {
public:
    virtual void ReceiverSlot0(); virtual void ReceiverSlot1(); virtual void ReceiverSlot2(); virtual void ReceiverSlot3();
    virtual void ReceiverSlot4(); virtual void ReceiverSlot5(); virtual void ReceiverSlot6(); virtual void ReceiverSlot7();
    virtual void ReceiverSlot8(); virtual void ReceiverSlot9(); virtual void ReceiverSlot10();
    virtual void EnableWorld(void* pWorldData);  // slot 11 (+0x58)
    virtual void DisableWorld(void* pWorldData); // slot 12 (+0x60)
};

class IWorldFlagReceiverProvider {
public:
    virtual IWorldFlagReceiver* GetReceiver(); // slot 0
};
extern IWorldFlagReceiverProvider* g_pWorldFlagReceiverProvider; // src: client.dll:0x118dae0

// client.dll:0x2bebe0
void CPhysicsGameSystem::OnWorldFlagChanged(IPhysicsSpawnGroupWorld* pWorld, bool bFlag) {
    bool bNewFlag = bFlag && g_pApplication->GetRunMode() != 2;

    for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (!m_mapSpawnGroupWorlds.IsValidIndex(i))
            continue;

        PhysicsWorld_t& world = m_mapSpawnGroupWorlds[i];
        if (world.m_pWorld != pWorld || world.m_bFlag18 == bNewFlag)
            continue;

        IWorldFlagReceiverProvider* pProvider = g_pWorldFlagReceiverProvider;
        world.m_bFlag18 = bNewFlag;
        IWorldFlagReceiver* pReceiver = pProvider->GetReceiver();
        if (pReceiver) {
            if (world.m_bFlag18)
                pReceiver->EnableWorld(world.m_pUnk10);
            else
                pReceiver->DisableWorld(world.m_pUnk10);
        }
        break;
    }
}
