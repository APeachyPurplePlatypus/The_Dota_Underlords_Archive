#pragma once
#include "entity_io_output.h"
#include "gameentitysystem.h"
#include "variant.h"

// Told about every output that fires; the entity system holds it at +0xda0 (client.dll:0xa6b5de).
// src: public Source 2 SDK entity2/entitysystem.h (the class name). guess: the methods; the slots are the ones used here.
class IEntityIONotify {
public:
    virtual void OnConnectionFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) = 0;   // slot 0: client.dll:0xa6b70c
    virtual void OnInputFired(CEntityInstance* pTarget, const char* pszInputName, CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value) = 0; // slot 1: server.dll:0x747f70
    virtual void OnConnectionRemoved(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) = 0; // slot 2: client.dll:0xa6b768
    virtual void OnOutputFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOOutputDesc_t* pOutput) = 0;           // slot 3: client.dll:0xa6b5fa
};
