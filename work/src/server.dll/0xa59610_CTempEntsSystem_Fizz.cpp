#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_fizz.h"

extern CTEFizz g_Fizz; // server.dll:0x11fb840, payload at 0x11fb888.

// src: guess - slot 16 posts TE_FizzId unless prediction suppresses it.
void CTempEntsSystem::Fizz(IRecipientFilter& filter, float delay, CBaseEntity* entity, uint32_t density, int32_t current) {
    if (SuppressTE(filter))
        return;

    int32_t index;
    entity->QueryEntIndex(&index);
    auto& msg = g_Fizz.m_Msg;
    // The server stores the index at +0x1c and the density argument at +0x18.
    msg.set_density(index);
    msg.set_entity(density);
    msg.set_current(current);

    auto* events = g_pGameEventSystem;
    auto* message = g_pFizzEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}
