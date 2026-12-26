#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_energy_splash.h"

extern CTEEnergySplash g_EnergySplash; // server.dll:0x0909f0 links the node at 0x11fb6c0.

// src: guess - server.dll:0xa5e400 fills and posts the energy splash message.
void TE_EnergySplash(IRecipientFilter& filter, float delay, const Vector* position, const Vector* direction, bool explosive) {
    auto& msg = g_EnergySplash.m_Msg;
    auto* pos = msg.mutable_pos();
    pos->set_x(position->x);
    pos->set_y(position->y);
    pos->set_z(position->z);
    auto* dir = msg.mutable_dir();
    dir->set_x(direction->x);
    dir->set_y(direction->y);
    dir->set_z(direction->z);
    msg.set_explosive(explosive);

    auto* events = g_pGameEventSystem;
    auto* message = g_pEnergySplashEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 18 posts TE_EnergySplashId unless prediction suppresses it.
void CTempEntsSystem::EnergySplash(IRecipientFilter& filter, float delay, const Vector* position, const Vector* direction, bool explosive) {
    if (!SuppressTE(filter))
        TE_EnergySplash(filter, delay, position, direction, explosive);
}
