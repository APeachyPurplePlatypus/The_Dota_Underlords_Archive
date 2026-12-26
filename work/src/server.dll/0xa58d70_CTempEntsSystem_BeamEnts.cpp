#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_beam_ents.h"
#include "source2/server_te_physics_prop.h"

extern CTEBeamEnts g_BeamEnts; // server.dll:0x11fb0c0

// src: guess - server.dll:0xa5adc0 builds and posts TE_BeamEntsId.
void TE_BeamEnts(IRecipientFilter& filter, float delay, CEntityIndex startEntity, CEntityIndex endEntity,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    auto& msg = g_BeamEnts.m_Msg;
    msg.set_startentity(startEntity.Get() > 0 ? (startEntity.Get() & 0xfff) | 0x1000 : 0);
    msg.set_endentity(endEntity.Get() > 0 ? (endEntity.Get() & 0xfff) | 0x1000 : 0);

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
    auto* message = g_pBeamEntsEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 4 forwards entity-to-entity beams unless prediction suppresses them.
void CTempEntsSystem::BeamEnts(IRecipientFilter& filter, float delay, CEntityIndex startEntity, CEntityIndex endEntity,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) {
    if (SuppressTE(filter))
        return;

    TE_BeamEnts(filter, delay, startEntity, endEntity, model, halo, startFrame, frameRate,
                life, width, endWidth, fadeLength, amplitude, r, g, b, a, speed);
}
