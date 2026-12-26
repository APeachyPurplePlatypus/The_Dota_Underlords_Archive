#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_decal.h"

extern CTEDecal g_Decal; // server.dll:0x11fb570, payload at 0x11fb5b8.

// src: guess - server.dll:0xa5d800 fills and posts the decal message.
void TE_Decal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* start, uint32_t entity, uint32_t hitbox, uint32_t index) {
    auto& msg = g_Decal.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_start();
    dir->set_x(start->x);
    dir->set_y(start->y);
    dir->set_z(start->z);
    msg.set_entity(entity);
    msg.set_hitbox(hitbox);
    msg.set_index(index);

    auto* events = g_pGameEventSystem;
    auto* message = g_pDecalEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 12 posts TE_DecalId unless prediction suppresses it.
void CTempEntsSystem::Decal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* start, uint32_t entity, uint32_t hitbox, uint32_t index) {
    if (!SuppressTE(filter))
        TE_Decal(filter, delay, origin, start, entity, hitbox, index);
}
