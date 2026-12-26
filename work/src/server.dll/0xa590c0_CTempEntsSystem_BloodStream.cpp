#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_blood_stream.h"
#include <string.h>

extern CTEBloodStream g_BloodStream; // server.dll:0x11fb2b0, payload at 0x11fb2f8.

// src: guess - server.dll:0xa5c7b0 packs RGBA and posts TE_BloodStreamId.
void TE_BloodStream(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, int r, int g, int b, int a, int amount) {
    auto& msg = g_BloodStream.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* dir = msg.mutable_direction();
    dir->set_x(direction->x);
    dir->set_y(direction->y);
    dir->set_z(direction->z);
    const Color color(r, g, b, a);
    uint32_t rgba;
    memcpy(&rgba, &color, sizeof(rgba));
    msg.set_color(rgba);
    msg.set_amount(amount);

    auto* events = g_pGameEventSystem;
    auto* message = g_pBloodStreamEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 7 forwards blood stream events unless prediction suppresses them.
void CTempEntsSystem::BloodStream(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, int r, int g, int b, int a, int amount) {
    if (!SuppressTE(filter))
        TE_BloodStream(filter, delay, origin, direction, r, g, b, a, amount);
}
