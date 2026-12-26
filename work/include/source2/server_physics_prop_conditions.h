#pragma once
// src: RTTI .?AVCPhysicsProp@@ slot 266 (server.dll:0x927fd0); str "player_held", "player_thrown", "player_dropped".
#include "source2/server_physics_object.h"

// guess: interface and method name; slot 12 stores a named bool
class IBreakConditionWriter {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void SetBool(const char* pszName, bool bValue); // slot 12 (+0x60)
};

// CPhysicsProp (server_entities.h) does not declare the method.
class CPhysicsPropConditionOps : public CPhysicsProp {
public:
    void GetBreakConditions(IBreakConditionWriter* pConditions); // server.dll:0x927fd0 (436 B); guess: name
};
