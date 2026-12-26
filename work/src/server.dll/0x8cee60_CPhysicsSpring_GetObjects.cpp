// src: RTTI .?AVCPhysicsSpring@@ (called by its slot 0x8cefd0); public Source SDK game/server/physconstraint.cpp GetObjects:
//      a missing object is replaced by the world.
#include "source2/notify_manager.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_physics_spring.h"
#include "source2/server_phys_world.h"

extern INotify* g_pNotify; // src: server.dll:0x12a96f0 (public Source SDK notify.h)

// server.dll:0x8cee60 (360 B)
void CPhysicsSpring::GetObjects(const CUtlSymbolLarge& nameStart, const CUtlSymbolLarge& nameEnd, IPhysicsObjectBody** ppStart, IPhysicsObjectBody** ppEnd) {
    IPhysicsObjectBody* pStart = FindPhysicsObjectByName(nameStart.String(), this);
    IPhysicsObjectBody* pEnd = FindPhysicsObjectByName(nameEnd.String(), this);

    if (!pStart) {
        pStart = GetFirstPhysicsWorld()->GetWorldObject(0);
    } else if (!pEnd) {
        // Try to make the world object consistently the first one
        pEnd = pStart;
        pStart = GetFirstPhysicsWorld()->GetWorldObject(0);
    } else {
        CBaseEntity* pEntity0 = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pStart->GetEntityHandle()));
        if (pEntity0)
            g_pNotify->AddListener(this, pEntity0);

        CBaseEntity* pEntity1 = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pEnd->GetEntityHandle()));
        if (pEntity1)
            g_pNotify->AddListener(this, pEntity1);
    }

    *ppStart = pStart;
    *ppEnd = pEnd;
}
