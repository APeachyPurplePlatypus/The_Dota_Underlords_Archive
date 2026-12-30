#pragma once
// src: RTTI (.?AVC_FuncElectrifiedVolume@@, client.dll vtable, slot 45 CreateVPhysics);
//      schema (work/schemas/client.dll.json: C_FuncElectrifiedVolume sizeof 1792, base C_FuncBrush/C_BaseModelEntity 0x6e8).
// Canonical Source 2 client C_FuncElectrifiedVolume header.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_game_particle_manager.h"

class C_FuncElectrifiedVolume : public C_BaseModelEntity {
public:
    bool CreateVPhysics() override; // slot 45 (+0x168): client.dll:0x7f7ca0 (185 B)

    ParticleIndex_t m_nAmbientEffect; // +0x6e8
    CUtlSymbolLarge m_EffectName;     // +0x6f0
    bool m_bState;                    // +0x6f8
};
static_assert(offsetof(C_FuncElectrifiedVolume, m_nAmbientEffect) == 0x6e8, "C_FuncElectrifiedVolume::m_nAmbientEffect");
static_assert(offsetof(C_FuncElectrifiedVolume, m_EffectName) == 0x6f0, "C_FuncElectrifiedVolume::m_EffectName");
static_assert(offsetof(C_FuncElectrifiedVolume, m_bState) == 0x6f8, "C_FuncElectrifiedVolume::m_bState");
static_assert(sizeof(C_FuncElectrifiedVolume) == 1792, "C_FuncElectrifiedVolume size");
