#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"

#include "source2/server_te_beam_points.h"

extern INetworkMessageInternal* g_pArmorRicochetEvent; // server.dll:0x12be080
extern CMsgTEArmorRicochet g_ArmorRicochet; // server.dll:0x11fb038

// src: guess - server.dll:0xa59d60 fills CMsgTEArmorRicochet.pos and .dir.
void TE_ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir) {
    auto* origin = g_ArmorRicochet.mutable_pos();
    origin->set_x(pos->x);
    origin->set_y(pos->y);
    origin->set_z(pos->z);
    auto* direction = g_ArmorRicochet.mutable_dir();
    direction->set_x(dir->x);
    direction->set_y(dir->y);
    direction->set_z(dir->z);
    auto* events = g_pGameEventSystem;
    auto* message = g_pArmorRicochetEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &g_ArmorRicochet, sizeof(g_ArmorRicochet));
}


// src: guess - CTempEntsSystem vtable slot 2 invokes the armor ricochet event unless suppressed.
void CTempEntsSystem::ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir) {
    if (!SuppressTE(filter))
        TE_ArmorRicochet(filter, delay, pos, dir);
}
