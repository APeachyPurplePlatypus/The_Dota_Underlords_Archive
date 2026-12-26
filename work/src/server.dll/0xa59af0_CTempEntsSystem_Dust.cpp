#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_dust.h"

extern CTEDust g_Dust; // server.dll:0x090d50 links the node at 0x11fb8e0.

// src: guess - server.dll:0xa5ec00 fills and posts the dust message.
void TE_Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) {
    auto& msg = g_Dust.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_direction();
    dir->set_x(direction->x);
    dir->set_y(direction->y);
    dir->set_z(direction->z);
    msg.set_size(size);
    msg.set_speed(speed);

    auto* events = g_pGameEventSystem;
    auto* message = g_pDustEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 24 posts TE_DustId unless prediction suppresses it.
void CTempEntsSystem::Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) {
    if (!SuppressTE(filter))
        TE_Dust(filter, delay, origin, direction, size, speed);
}
