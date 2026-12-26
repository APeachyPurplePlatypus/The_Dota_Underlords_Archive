#pragma once
// src: RTTI (.?AVCNavPhysicsInterface@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0xa016e0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CNavPhysicsInterface engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

void Server_NavPhysWorldSpaceBounds(CCollisionProperty* pProp, Vector* pMins, Vector* pMaxs); // src: server.dll:0x721740

// ---- CNavPhysicsInterface (server.dll engine navigation physics adapter) ----
class CNavPhysicsInterface {
public:
    virtual ~CNavPhysicsInterface();

    void GetEntityWorldBounds(CBaseEntity* pEntity, Vector* pMins, Vector* pMaxs); // server.dll:0xa016e0 (174 B)
};
