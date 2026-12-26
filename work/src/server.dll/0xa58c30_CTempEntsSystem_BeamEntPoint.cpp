#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_beam_points.h"
#include "source2/server_te_physics_prop.h"

extern Vector vec3_origin; // server.dll:0x12557a0
extern CMsgTEBeamEntPoint g_BeamEntPointMessage; // server.dll:0x1297e18
extern INetworkMessageInternal* g_pBeamEntPointEvent; // server.dll:0x12be078

static_assert(sizeof(CMsgTEBeamEntPoint) == 0x38, "TE_BeamEntPointId message size");

// src: guess - server.dll:0xa5a400 builds and posts TE_BeamEntPointId.
void TE_BeamEntPoint(IRecipientFilter& filter, float delay, CEntityIndex startEntity, const Vector* start,
                  CEntityIndex endEntity, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    auto& msg = g_BeamEntPointMessage;
    msg.set_startentity(startEntity.Get() > 0 ? (startEntity.Get() & 0xfff) | 0x1000 : 0);
    msg.set_endentity(endEntity.Get() > 0 ? (endEntity.Get() & 0xfff) | 0x1000 : 0);

    if (!start)
        start = &vec3_origin;
    if (!end)
        end = &vec3_origin;
    auto* from = msg.mutable_start();
    from->set_x(start->x);
    from->set_y(start->y);
    from->set_z(start->z);
    auto* to = msg.mutable_end();
    to->set_x(end->x);
    to->set_y(end->y);
    to->set_z(end->z);

    uint64_t id;
    g_pResourceSystem->GetResourceId(&id, model.m_pBinding);
    msg.mutable_base()->set_modelindex(id);
    g_pResourceSystem->GetResourceId(&id, halo.m_pBinding);
    msg.mutable_base()->set_haloindex(id);
    msg.mutable_base()->set_startframe(startFrame);
    msg.mutable_base()->set_framerate(frameRate);
    msg.mutable_base()->set_life(life);
    msg.mutable_base()->set_width(width);
    msg.mutable_base()->set_endwidth(endWidth);
    msg.mutable_base()->set_fadelength(fadeLength);
    msg.mutable_base()->set_amplitude(amplitude);
    msg.mutable_base()->set_speed(speed);
    msg.mutable_base()->set_color(uint8_t(r) | (uint8_t(g) << 8) | (uint8_t(b) << 16) | (uint32_t(uint8_t(a)) << 24));

    auto* events = g_pGameEventSystem;
    auto* message = g_pBeamEntPointEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 3 forwards beam entities and optional endpoint positions unless prediction suppresses them.
void CTempEntsSystem::BeamEntPoint(IRecipientFilter& filter, float delay, CEntityIndex startEntity, const Vector* start,
                  CEntityIndex endEntity, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    if (SuppressTE(filter))
        return;

    TE_BeamEntPoint(filter, delay, startEntity, start, endEntity, end, model, halo, startFrame, frameRate,
                life, width, endWidth, fadeLength, amplitude, r, g, b, a, speed);
}
