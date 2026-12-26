// src: client.dll; public SDK game/client/fx_tracer.cpp (GetTracerOrigin, FX_TracerSound, TracerSoundCallback). The effect name
//      "TracerSound" stands in front of the callback in the effect table entry client.dll:0x10be190. Area game.
#include "source2/effect_dispatch_data.h"

Vector GetTracerOrigin(const CEffectData& data);                                 // client.dll:0x855570
void FX_TracerSound(const Vector& start, const Vector& end, int iTracerType); // client.dll:0x8c5f40

// client.dll:0x8568c0
void TracerSoundCallback(const CEffectData& data) {
    Vector vecStart = GetTracerOrigin(data);
    FX_TracerSound(vecStart, data.m_vOrigin, data.m_fFlags);
}
