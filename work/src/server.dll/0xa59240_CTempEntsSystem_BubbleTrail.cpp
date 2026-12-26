#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_bubble_trail.h"

extern CTEBubbleTrail g_BubbleTrail; // server.dll:0x11fb4c0, payload at 0x11fb508.

// src: guess - server.dll:0xa5d430 fills and posts the bubble trail message.
void TE_BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed) {
    auto& msg = g_BubbleTrail.m_Msg;
    auto* lower = msg.mutable_mins();
    lower->set_x(mins->x);
    lower->set_y(mins->y);
    lower->set_z(mins->z);
    auto* upper = msg.mutable_maxs();
    upper->set_x(maxs->x);
    upper->set_y(maxs->y);
    upper->set_z(maxs->z);
    msg.set_waterz(waterz);
    msg.set_count(count < 255 ? count : 255);
    msg.set_speed(speed);

    auto* events = g_pGameEventSystem;
    auto* message = g_pBubbleTrailEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 11 posts TE_BubbleTrailId unless prediction suppresses it.
void CTempEntsSystem::BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed) {
    if (!SuppressTE(filter))
        TE_BubbleTrail(filter, delay, mins, maxs, waterz, count, speed);
}
