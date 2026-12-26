// src: public Source SDK game/server/baseentity.cpp CBaseEntity::InputKillHierarchy; data description server.dll:0x7d22c0.
#include "source2/entity_io.h"
#include "source2/notify_manager.h"
#include "source2/server_entity_handle_lookup.h"

extern INotify* g_pNotify; // src: server.dll:0x12a96f0 (public Source SDK notify.h)

// server.dll:0x7d9cb0 (286 B): removes this entity and all its children
void CBaseEntity::InputKillHierarchy(inputdata_t& inputdata) {
    CBaseEntity* pChild;
    CBaseEntity* pNext;
    for (pChild = FirstMoveChild(); pChild; pChild = pNext) {
        pNext = pChild->NextMovePeer();
        pChild->InputKillHierarchy(inputdata);
    }

    // tell owner ( if any ) that we're dead. This is mostly for NPCMaker functionality.
    CBaseEntity* pOwner = GetOwnerEntity();
    if (pOwner) {
        pOwner->DeathNotice(this);
        SetOwnerEntity(nullptr);
    }

    // Tell my followers and the listeners that this entity is destroyed
    notify_destroy_params_t destroy;
    notify_system_event_params_t params(&destroy);
    g_pNotify->ReportEvent(this, NOTIFY_EVENT_DESTROY, &params);

    FUN_00b2b7e0(g_pGameEntitySystem, this); // UTIL_Remove
}
