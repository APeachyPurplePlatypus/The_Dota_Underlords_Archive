#pragma once
// The manager that entity classes tell when a glowing entity goes away.
// src: client.dll:0x10ab850; the same vtable view as IBeamGlowManager (client_beam.h) and its siblings, for new code
#include "client_entities.h"
#include "entity_spawner.h" // GetEntityRefEHandle

class IGlowObjectManager { // guess: name
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlowObject(uint32_t hEntity); // slot 2 (+0x10)
};
extern IGlowObjectManager* g_pGlowObjectManager; // src: client.dll:0x10ab850
