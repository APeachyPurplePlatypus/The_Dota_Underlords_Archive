#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_beam_points.h"
#include "source2/server_te_physics_prop.h"

extern Vector vec3_origin; // server.dll:0x12557a0
extern CTEBeamPoints g_BeamPoints; // server.dll:0x11fb160

// src: guess - server.dll:0xa5b5e0 builds and posts TE_BeamPointsId.
void TE_BeamPoints(IRecipientFilter& filter, float delay, const Vector* start, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    auto& msg = g_BeamPoints.m_Msg;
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
    auto* message = g_pBeamPointsEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 5 forwards point-to-point beams unless prediction suppresses them.
void CTempEntsSystem::BeamPoints(IRecipientFilter& filter, float delay, const Vector* start, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    if (SuppressTE(filter))
        return;

    TE_BeamPoints(filter, delay, start, end, model, halo, startFrame, frameRate,
                life, width, endWidth, fadeLength, amplitude, r, g, b, a, speed);
}
