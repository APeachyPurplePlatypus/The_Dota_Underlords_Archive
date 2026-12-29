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

class IPhysicsBody;

class IVPhysics2World {
public:
    virtual void WorldSlot0(); virtual void WorldSlot1(); virtual void WorldSlot2(); virtual void WorldSlot3(); virtual void WorldSlot4();
    virtual void WorldSlot5(); virtual void WorldSlot6(); virtual void WorldSlot7(); virtual void WorldSlot8();
    virtual IPhysicsMotionController* CreateMotionController(IMotionEvent* pHandler); // slot 9 (+0x48): 0x89f5ee
    virtual void DestroyMotionController(IPhysicsMotionController* pController);        // slot 10 (+0x50): 0x89f666
    virtual void WorldSlot11(); virtual void WorldSlot12(); virtual void WorldSlot13();
    virtual IPhysicsObjectBody* GetWorldObject(int nIndex); // slot 14 (+0x70)
    virtual void WorldSlot15(); virtual void WorldSlot16(); virtual void WorldSlot17(); virtual void WorldSlot18(); virtual void WorldSlot19();
    virtual void WorldSlot20(); virtual void WorldSlot21(); virtual void WorldSlot22(); virtual void WorldSlot23(); virtual void WorldSlot24();
    virtual void WorldSlot25(); virtual void WorldSlot26(); virtual void WorldSlot27(); virtual void WorldSlot28(); virtual void WorldSlot29();
    virtual void WorldSlot30(); virtual void WorldSlot31(); virtual void WorldSlot32(); virtual void WorldSlot33(); virtual void WorldSlot34();
    virtual void WorldSlot35(); virtual void WorldSlot36(); virtual void WorldSlot37(); virtual void WorldSlot38(); virtual void WorldSlot39();
    virtual void WorldSlot40(); virtual void WorldSlot41(); virtual void WorldSlot42(); virtual void WorldSlot43(); virtual void WorldSlot44();
    virtual void WorldSlot45(); virtual void WorldSlot46(); virtual void WorldSlot47(); virtual void WorldSlot48(); virtual void WorldSlot49();
    virtual void WorldSlot50(); virtual void WorldSlot51(); virtual void WorldSlot52(); virtual void WorldSlot53(); virtual void WorldSlot54();
    virtual void WorldSlot55(); virtual void WorldSlot56(); virtual void WorldSlot57(); virtual void WorldSlot58(); virtual void WorldSlot59();
    virtual void WorldSlot60(); virtual void WorldSlot61(); virtual void WorldSlot62(); virtual void WorldSlot63(); virtual void WorldSlot64();
    virtual void WorldSlot65(); virtual void WorldSlot66(); virtual void WorldSlot67(); virtual void WorldSlot68(); virtual void WorldSlot69();
    virtual void WorldSlot70(); virtual void WorldSlot71(); virtual void WorldSlot72(); virtual void WorldSlot73(); virtual void WorldSlot74();
    virtual void WorldSlot75(); virtual void WorldSlot76(); virtual void WorldSlot77(); virtual void WorldSlot78(); virtual void WorldSlot79();
    virtual void WorldSlot80(); virtual void WorldSlot81(); virtual void WorldSlot82(); virtual void WorldSlot83(); virtual void WorldSlot84();
    virtual void WorldSlot85(); virtual void WorldSlot86(); virtual void WorldSlot87(); virtual void WorldSlot88(); virtual void WorldSlot89();
    virtual void WorldSlot90();
    virtual IPhysicsBody* CreateBody(); // slot 91 (+0x2d8): server.dll:0x9201d3; guess: name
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
