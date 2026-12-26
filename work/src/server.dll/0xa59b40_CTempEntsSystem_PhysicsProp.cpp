#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_physics_prop.h"

extern CTEPhysicsProp g_PhysicsProp; // server.dll:0x11fbf10

// src: guess - server.dll:0xa65f00 builds and posts TE_PhysicsPropId.
void TE_PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b) {
    auto& msg = g_PhysicsProp.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* rot = msg.mutable_angles();
    rot->set_x(angles->x);
    rot->set_y(angles->y);
    rot->set_z(angles->z);
    auto* vel = msg.mutable_velocity();
    vel->set_x(velocity->x);
    vel->set_y(velocity->y);
    vel->set_z(velocity->z);

    uint64_t id;
    g_pResourceSystem->GetResourceId(&id, model.m_pBinding);
    msg.set_modelindex(id);
    msg.set_flags(flags);
    msg.set_effects(effects);
    msg.set_color(uint8_t(r) | (uint8_t(g) << 8) | (uint8_t(b) << 16) | 0xff000000u);
    msg.set_skin(skin);
    if (fabsf(scale - 1.0f) > 0.01f)
        msg.set_scale(scale);
    else
        msg.clear_scale();

    auto* events = g_pGameEventSystem;
    auto* message = g_pPhysicsPropEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 25 forwards physics props unless prediction suppresses them.
void CTempEntsSystem::PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b) {
    if (!SuppressTE(filter))
        TE_PhysicsProp(filter, delay, model, skin, origin, angles, scale, velocity, flags, effects, r, g, b);
}
