#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_bubbles.h"

extern CTEBubbles g_Bubbles; // server.dll:0x11fb410, payload at 0x11fb458.

// src: guess - server.dll:0xa5d060 fills and posts the bubbles message.
void TE_Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed) {
    auto& msg = g_Bubbles.m_Msg;
    auto* lower = msg.mutable_mins();
    lower->set_x(mins->x);
    lower->set_y(mins->y);
    lower->set_z(mins->z);
    auto* upper = msg.mutable_maxs();
    upper->set_x(maxs->x);
    upper->set_y(maxs->y);
    upper->set_z(maxs->z);
    msg.set_height(height);
    msg.set_count(count);
    msg.set_speed(speed);

    auto* events = g_pGameEventSystem;
    auto* message = g_pBubblesEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 10 posts TE_BubblesId unless prediction suppresses it.
void CTempEntsSystem::Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed) {
    if (!SuppressTE(filter))
        TE_Bubbles(filter, delay, mins, maxs, height, count, speed);
}
