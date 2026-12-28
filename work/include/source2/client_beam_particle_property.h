#pragma once
// src: the call client.dll:0xbc4a90 on C_BaseEntity +0x3f8 (schema m_Particles). guess: the class name; particleslib_prop.h has the
//      full class, but it cannot be included together with client_entities.h
class CNewParticleEffect;

struct CBeamParticleProperty { // C_BaseEntity::m_Particles
    void StopEmissionAndDestroyImmediately(CNewParticleEffect* pEffect); // src: client.dll:0xbc4a90 (Source SDK CParticleProperty name, guess)
};
