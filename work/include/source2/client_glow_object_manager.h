#pragma once
// The manager that entity classes tell when a glowing entity goes away.
// src: client.dll:0x10ab850; the same vtable view as IBeamGlowManager (client_beam.h) and its siblings, for new code
#include "client_entities.h"
#include "entity_spawner.h" // GetEntityRefEHandle

class IGlowObjectManager { // guess: name
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlowObject(uint32_t hEntity); // slot 2 (+0x10)
    virtual void UpdateGlowState();                      // slot 3 (+0x18) src: guess
    virtual void ClearGlowObjects();                     // slot 4 (+0x20) src: guess
    virtual bool HasEntityDecals(uint32_t hEntity, void* pSceneObj); // slot 5 (+0x28) src: guess - client.dll:0x5ff6e5
    virtual void TransferEntityDecals(CEntityHandle hSource, CEntityHandle hDest); // slot 6 (+0x30) src: guess - client.dll:0x892b99
};
extern IGlowObjectManager* g_pGlowObjectManager; // src: client.dll:0x10ab850
