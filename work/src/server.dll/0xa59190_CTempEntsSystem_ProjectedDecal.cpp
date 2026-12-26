#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_projected_decal.h"

extern CTEProjectedDecal g_ProjectedDecal; // server.dll:0x11fc080, payload at 0x11fc0c8.

// src: guess - server.dll:0xa66580 fills and posts the projected decal message.
void TE_ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index) {
    auto& msg = g_ProjectedDecal.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_angles();
    dir->set_x(angles->x);
    dir->set_y(angles->y);
    dir->set_z(angles->z);
    msg.set_distance(distance);
    msg.set_index(index);

    auto* events = g_pGameEventSystem;
    auto* message = g_pProjectedDecalEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 9 posts TE_ProjectedDecalId unless prediction suppresses it.
void CTempEntsSystem::ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index) {
    if (!SuppressTE(filter))
        TE_ProjectedDecal(filter, delay, origin, angles, distance, index);
}
