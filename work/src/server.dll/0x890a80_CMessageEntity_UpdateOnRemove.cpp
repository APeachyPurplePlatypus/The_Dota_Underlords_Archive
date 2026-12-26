// src: RTTI .?AVCMessageEntity@@ slot 10; removes the entity from the list that Activate (0x890930) fills.
#include "source2/server_message_entity.h"
#include "source2/server_entity_handle_list.h"

void BaseEntityUpdateOnRemove(CBaseEntity* pSelf); // src: server.dll:0x7d5ab0
extern CUtlVector<CHandle<CMessageEntity> > g_MessageEntities; // src: server.dll:0x1281af8

// server.dll:0x890a80 (361 B)
void CMessageEntity::UpdateOnRemove() {
    g_MessageEntities.FindAndRemove(CHandle<CMessageEntity>(HandleFromEntity(this)));
    BaseEntityUpdateOnRemove(this);
}
