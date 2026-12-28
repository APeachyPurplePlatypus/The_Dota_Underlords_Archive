#pragma once
// The particle manager of the client, a static inside its accessor.
#include "particleslib.h"

// src: client.dll:0xbc7300 constructs it, 0xc80950 is the exit handler. guess: name
class CClientParticleMgr : public CParticleMgr {
public:
    CClientParticleMgr();  // src: client.dll:0xbc7300
    ~CClientParticleMgr(); // src: client.dll:0xbc7380
};

static inline CClientParticleMgr* ParticleMgr() {
    static CClientParticleMgr s_ParticleMgr; // src: client.dll:0x119e050
    return &s_ParticleMgr;
}
