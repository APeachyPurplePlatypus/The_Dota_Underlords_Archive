#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_world_decal.h"

extern CTEWorldDecal g_WorldDecal; // server.dll:0x091a00 links the node at 0x11fc280.

// src: guess - server.dll:0xa66e40 fills and posts the world decal message.
void TE_WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) {
    auto& msg = g_WorldDecal.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_normal();
    dir->set_x(normal->x);
    dir->set_y(normal->y);
    dir->set_z(normal->z);
    msg.set_index(index);

    auto* events = g_pGameEventSystem;
    auto* message = g_pWorldDecalEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 22 posts TE_WorldDecalId unless prediction suppresses it.
void CTempEntsSystem::WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) {
    if (!SuppressTE(filter))
        TE_WorldDecal(filter, delay, origin, normal, index);
}
