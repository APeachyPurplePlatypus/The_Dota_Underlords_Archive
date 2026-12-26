#pragma once
// A control point set to a value that the caller makes up (a radius, a count), as opposed to the position of a unit.
// src: in 21 of 26 callers of server.dll:0x725f60 (0x34a5e0, 0x306b40, 0x1558a0, 0xd5ae0 ..) the vector of such a call lies on the stack slot of the
//      Vector that SetParticleControlEnt takes by value; the compiler does that when the value is a by-value parameter too (invented example, 14
//      variants, work/notes/stack-slot-order-ab2.md). guess: name
#include "../../../include/source2/server_dac_particlemgr.h"

inline void SetParticleControlValue(ParticleIndex_t nParticle, int32_t nControlPoint, Vector vecValue)
{
    g_pDACParticleManager->SetParticleControl(nParticle.m_Data, nControlPoint, vecValue);
}
