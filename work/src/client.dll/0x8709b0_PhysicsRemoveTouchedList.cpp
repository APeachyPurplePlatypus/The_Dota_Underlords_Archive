// src: FUN_8709b0 (client.dll, 201 B, 5-chunk chain): touch-link list teardown of an entity. Callees FUN_a6a7a0
//      (data object of an entity identity by type, edx = 0), FUN_870850 (per-link notify of the touched entity),
//      CEntityIdentityLinkOps::ClearDataObjectType (client.dll:0xa6a580, engine_entityio_p23.h), pool free
//      client.dll:0xc07900 on the pool at client.dll:0x115d388, counter client.dll:0x118ee80.
// guess: names after Source SDK physics_main_shared.cpp (C_BaseEntity::PhysicsRemoveTouchedList, a static member there;
//      namespace scope here because the frozen client_entities.h does not declare it), touchlink_t, FreeTouchLink,
//      g_EdictTouchLinks, linksallocated, PhysicsNotifyOtherOfUntouch, TOUCHLINK = data object type 0. The body has the
//      SDK shape minus the touchStamp reset.
// Inline entity-handle lookup, client form (a): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast (plus /Iwork/include for engine_entityio_p23.h).

#include "include/w193_entity_lookup.h"
#include "../../include/source2/engine_entityio_p23.h"

enum { TOUCHLINK = 0 };

// Touch link node (Source SDK touchlink_t; fields up to prevLink).
struct touchlink_t {
    CHandle<C_BaseEntity> entityTouched; // +0x00
    int touchStamp;                      // +0x04
    touchlink_t* nextLink;               // +0x08
    touchlink_t* prevLink;               // +0x10
};

class CUtlMemoryPool {
public:
    void Free(void* pMem); // src: client.dll:0xc07900
};

extern CUtlMemoryPool g_EdictTouchLinks; // src: client.dll:0x115d388
extern int linksallocated;               // src: client.dll:0x118ee80

void* FUN_a6a7a0(CEntityIdentity* pIdentity, int nType);                  // src: client.dll:0xa6a7a0
void PhysicsNotifyOtherOfUntouch(C_BaseEntity* ent, C_BaseEntity* other); // src: client.dll:0x870850

inline void FreeTouchLink(touchlink_t* link)
{
    --linksallocated;
    g_EdictTouchLinks.Free(link);
}

void PhysicsRemoveTouchedList(C_BaseEntity* ent)
{
    touchlink_t* root = (touchlink_t*)FUN_a6a7a0(ent->m_pEntity, TOUCHLINK);
    if (root)
    {
        touchlink_t* link = root->nextLink;
        while (link && link != root)
        {
            touchlink_t* nextLink = link->nextLink;

            // notify the other entity that this ent has gone away
            PhysicsNotifyOtherOfUntouch(ent, EntityFromHandle(link->entityTouched));

            FreeTouchLink(link);
            link = nextLink;
        }

        static_cast<CEntityIdentityLinkOps*>(ent->m_pEntity)->ClearDataObjectType(TOUCHLINK);
    }
}
