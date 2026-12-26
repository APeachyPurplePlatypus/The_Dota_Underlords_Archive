#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_bsp_decal.h"

extern CTEBSPDecal g_BSPDecal; // server.dll:0x11fb360, payload at 0x11fb3a8.

// src: guess - server.dll:0xa5cbd0 fills and posts the decal message.
void TE_BSPDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, const Vector* sAxis, uint32_t entity, uint32_t index) {
    auto& msg = g_BSPDecal.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_normal();
    dir->set_x(normal->x);
    dir->set_y(normal->y);
    dir->set_z(normal->z);
    auto* axis = msg.mutable_saxis();
    axis->set_x(sAxis->x);
    axis->set_y(sAxis->y);
    axis->set_z(sAxis->z);
    msg.set_entity(entity);
    msg.set_index(index);

    auto* events = g_pGameEventSystem;
    auto* message = g_pBSPDecalEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 8 posts TE_BSPDecalId unless prediction suppresses it.
void CTempEntsSystem::BSPDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, const Vector* sAxis, uint32_t entity, uint32_t index) {
    if (!SuppressTE(filter))
        TE_BSPDecal(filter, delay, origin, normal, sAxis, entity, index);
}
