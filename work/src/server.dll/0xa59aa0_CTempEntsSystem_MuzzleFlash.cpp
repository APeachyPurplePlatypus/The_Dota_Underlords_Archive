#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_muzzle_flash.h"

extern CTEMuzzleFlash g_MuzzleFlash; // server.dll:0x11fbe60, payload at 0x11fbea8.

// src: guess - server.dll:0xa65b50 fills and posts the muzzle flash message.
void TE_MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) {
    auto& msg = g_MuzzleFlash.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_angles();
    dir->set_x(angles->x);
    dir->set_y(angles->y);
    dir->set_z(angles->z);
    msg.set_scale(scale);
    msg.set_type(type);

    auto* events = g_pGameEventSystem;
    auto* message = g_pMuzzleFlashEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 23 posts TE_MuzzleFlashId unless prediction suppresses it.
void CTempEntsSystem::MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) {
    if (!SuppressTE(filter))
        TE_MuzzleFlash(filter, delay, origin, angles, scale, type);
}
