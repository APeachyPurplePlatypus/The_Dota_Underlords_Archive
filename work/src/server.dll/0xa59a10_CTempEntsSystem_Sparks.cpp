#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_sparks.h"

extern CTESparks g_Sparks; // server.dll:0x091920 links the node at 0x11fc1d0.

// src: guess - server.dll:0xa66a50 fills and posts the sparks message.
void TE_Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) {
    auto& msg = g_Sparks.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    msg.set_magnitude(magnitude);
    msg.set_length(length);

    const float x = direction ? direction->x : 0.0f;
    const float y = direction ? direction->y : 0.0f;
    const float z = direction ? direction->z : 0.0f;
    auto* dir = msg.mutable_direction();
    dir->set_x(x);
    dir->set_y(y);
    dir->set_z(z);

    auto* events = g_pGameEventSystem;
    auto* message = g_pSparksEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 21 posts TE_SparksId unless prediction suppresses it.
void CTempEntsSystem::Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) {
    if (!SuppressTE(filter))
        TE_Sparks(filter, delay, origin, magnitude, length, direction);
}
