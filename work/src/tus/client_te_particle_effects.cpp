// Client side of the temporary entities that only dispatch a particle system, one /GL group with DispatchParticleEffect.
// src: slot 2 of each class registers its handler (client.dll:0x8ce870 CTEEnergySplash, 0x8cf860 CTEDust, 0x8d1d70 CTESparks and so on);
//      messages work/protos/te.proto; str "particles/generic_fx/fx_energysplash.vpcf", "fx_dust.vpcf", "fx_electricspark.vpcf".
// The callee DispatchParticleEffect (client.dll:0x868850) is a real neighbour that does not match yet; see client_particle_dispatch.group.json.
#include "client_particle_dispatch.cpp"

#include "source2/client_temp_entities.h"

// client.dll:0x8ce8d0
bool CTEEnergySplash::OnMessage(const CMsgTEEnergySplash& msg) {
    Vector vecPos(msg.pos().x(), msg.pos().y(), msg.pos().z());
    Vector vecDir(msg.dir().x(), msg.dir().y(), msg.dir().z());
    QAngle vecAngles;
    VectorAngles(vecDir, vecAngles);
    DispatchParticleEffect("particles/generic_fx/fx_energysplash.vpcf", vecPos, vecAngles);
    return true;
}

// client.dll:0x8cf8c0
bool CTEDust::OnMessage(const CMsgTEDust& msg) {
    Vector vecOrigin(msg.origin().x(), msg.origin().y(), msg.origin().z());
    Vector vecDirection(msg.direction().x(), msg.direction().y(), msg.direction().z());
    QAngle vecAngles;
    VectorAngles(vecDirection, vecAngles);
    DispatchParticleEffect("particles/generic_fx/fx_dust.vpcf", vecOrigin, vecAngles);
    return true;
}

// Public SDK game/client/fx_sparks.cpp FX_ElectricSpark; magnitude and trail length have no use in this version.
static inline void FX_ElectricSpark(const Vector& pos, int nMagnitude, int nTrailLength, const Vector* vecDir) {
    QAngle vecAngles;
    VectorAngles(vecDir ? *vecDir : Vector(0.0f, 0.0f, 1.0f), vecAngles); // the optional direction is the SDK's; guess: the default
    DispatchParticleEffect("particles/generic_fx/fx_electricspark.vpcf", pos, vecAngles);
}

// client.dll:0x8d1dd0
bool CTESparks::OnMessage(const CMsgTESparks& msg) {
    Vector vecOrigin(msg.origin().x(), msg.origin().y(), msg.origin().z());
    Vector vecDirection(msg.direction().x(), msg.direction().y(), msg.direction().z());
    FX_ElectricSpark(vecOrigin, msg.magnitude(), msg.length(), &vecDirection);
    return true;
}

// client.dll:0x8d0270
bool CTEGlowSprite::OnMessage(const CMsgTEGlowSprite& msg) {
    Vector vecOrigin(msg.origin().x(), msg.origin().y(), msg.origin().z());
    DispatchParticleEffect("particles/generic_fx/te_glowsprite.vpcf", vecOrigin, vec3_angle);
    return true;
}

// client.dll:0x8d0190, plays the effect without sending it
void CTEGlowSprite::Dispatch(IRecipientFilter* pFilter) {
    OnMessage(m_Msg);
}

// client.dll:0x8d05e0
bool CTELargeFunnel::OnMessage(const CMsgTELargeFunnel& msg) {
    Vector vecOrigin(msg.origin().x(), msg.origin().y(), msg.origin().z());
    DispatchParticleEffect("particles/generic_fx/large_funnel.vpcf", vecOrigin, vec3_angle);
    return true;
}

// client.dll:0x8d0500, plays the effect without sending it
void CTELargeFunnel::Dispatch(IRecipientFilter* pFilter) {
    OnMessage(m_Msg);
}

// client.dll:0x8d1be0
bool CTESmoke::OnMessage(const CMsgTESmoke& msg) {
    QAngle vecAngles;
    VectorAngles(Vector(0.0f, 0.0f, 1.0f), vecAngles);
    Vector vecOrigin(msg.origin().x(), msg.origin().y(), msg.origin().z());
    DispatchParticleEffect("particles/generic_fx/fx_smoke.vpcf", vecOrigin, vecAngles);
    return true;
}

// client.dll:0x8d1ae0, plays the effect without sending it
void CTESmoke::Dispatch(IRecipientFilter* pFilter) {
    OnMessage(m_Msg);
}
