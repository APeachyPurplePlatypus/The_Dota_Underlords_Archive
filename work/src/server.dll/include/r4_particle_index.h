#pragma once
// src: schema ParticleIndex_t (work/schemas/server.dll.json: class ParticleIndex_t, size 4, field m_Data uint32_t at +0).
// The FX-index members of the DAC abilities/modifiers (schema m_nFXIndex) behave as this 4-byte class: the shipped
// release code compares m_Data straight from memory and then copies the whole index again to pass it BY VALUE
// (server.dll 0x0f7f20, 0x0f7f70, 0x17c370, 0x3356a0, 0x113110, 0x38b180). A plain int32_t member lets MSVC fold the
// two reads into one register (work/notes/levers-r4.md, blocker C).
#include <stdint.h>

struct ParticleIndex_t {
    uint32_t m_Data; // +0x00 src: schema
};
static_assert(sizeof(ParticleIndex_t) == 4, "ParticleIndex_t size");
