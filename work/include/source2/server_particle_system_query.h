#pragma once
// What the particle system asks the server about the game. The client class is in client_particlequery.h.
// src: public Source SDK game/shared/particlesystemquery.cpp; RTTI .?AVCParticleSystemQuery@@ (server.dll, 53 slots)
#include "server_entities.h"

class CParticleSystemQuery {
public:
    virtual ~CParticleSystemQuery();
    Vector GetLocalPlayerPos(); // vtable slot 10 (+0x50): server.dll:0x89de30 (Source SDK name)
    void GetLocalPlayerEyeVectors(Vector* pForward, Vector* pLeft, Vector* pUp); // vtable slot 11 (+0x58): server.dll:0x89dee0 (Source SDK name); arguments as in client.dll:0x86df60

    int32_t m_nMode; // +0x08 guess: name; the local player is asked only when it is 0
};
