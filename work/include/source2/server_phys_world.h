#pragma once
// src: public Source SDK vphysics_interface.h / physics.cpp: the object of the world (g_PhysWorldObject) and the search by name.
//      Slot 14 is used by server.dll:0x8ceec7 (CPhysicsSpring) with the index 0. guess: slot name.
#include "physics_game_system.h"
#include "server_motion_event.h"
#include "server_physics_object.h"

// src: public Source SDK vphysics_interface.h IPhysicsMotionController; slots by their use in server.dll:0x89f080, 0x89f460, 0x8a1a60.
class IPhysicsMotionController {
public:
    virtual void ControllerSlot0();
    virtual void SetEventHandler(IMotionEvent* pHandler);                            // slot 1 (+0x08)
    virtual void ControllerSlot2();
    virtual void AttachObject(IPhysicsObjectBody* pObject, bool bCheckIfAlreadyAttached); // slot 3 (+0x18)
    virtual void ControllerSlot4(); virtual void ControllerSlot5(); virtual void ControllerSlot6(); virtual void ClearObjects(); /* slot 7 (+0x38): server.dll:0x8333b0; public Source SDK IPhysicsMotionController */
    virtual void WakeObjects(); // slot 8 (+0x40)
};

class IVPhysics2World {
public:
    virtual void WorldSlot0(); virtual void WorldSlot1(); virtual void WorldSlot2(); virtual void WorldSlot3(); virtual void WorldSlot4();
    virtual void WorldSlot5(); virtual void WorldSlot6(); virtual void WorldSlot7(); virtual void WorldSlot8();
    virtual IPhysicsMotionController* CreateMotionController(IMotionEvent* pHandler); // slot 9 (+0x48): 0x89f5ee
    virtual void DestroyMotionController(IPhysicsMotionController* pController);        // slot 10 (+0x50): 0x89f666
    virtual void WorldSlot11(); virtual void WorldSlot12(); virtual void WorldSlot13();
    virtual IPhysicsObjectBody* GetWorldObject(int nIndex); // slot 14 (+0x70)
};

IPhysicsObjectBody* FindPhysicsObjectByName(const char* pName, CBaseEntity* pErrorEntity); // server.dll:0x8b1820

// The entry of a physics world; server.dll:0x3f7e90 finds it by world group and spawn group.
struct PhysicsWorldEntry_t { // guess: name
    void* m_pUnknown00;       // +0x00 no reader in the matched functions
    IVPhysics2World* m_pWorld; // +0x08
};
extern void* g_pPhysicsWorldMgr; // src: server.dll:0x125e688; guess: name
PhysicsWorldEntry_t* PhysicsWorldMgr_GetWorld(void* pMgr, int32_t nWorldId, uint32_t nSpawnGroup); // src: server.dll:0x3f7e90; guess: name

// The physics world an entity belongs to (public Source SDK: the global physenv).
inline IVPhysics2World* GetPhysicsWorld(const CBaseEntity* pEntity) { // guess: name
    uint32_t nSpawnGroup = pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0u;
    return PhysicsWorldMgr_GetWorld(g_pPhysicsWorldMgr, static_cast<int32_t>(pEntity->m_worldGroupId), nSpawnGroup)->m_pWorld;
}
