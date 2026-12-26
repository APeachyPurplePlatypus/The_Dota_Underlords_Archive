#pragma once
// src: RTTI .?AVC_PathParticleRope@@ (base C_BaseEntity)
#include "client_entities.h"

// Members not reconstructed yet: never allocate, copy or take sizeof of it.
class C_PathParticleRope : public C_BaseEntity {
public:
    // Callbacks for changed network fields; the names are the strings registered with them (client.dll:0x310070).
    void pinStateChanged();    // src: client.dll:0x7428c0
    void parametersChanged();  // src: client.dll:0x7428d0
    void effectStateChanged(); // src: client.dll:0x7428b0
};
