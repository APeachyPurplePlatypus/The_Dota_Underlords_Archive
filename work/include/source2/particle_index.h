#pragma once
#include <stdint.h>

// src: schema ParticleIndex_t (server.dll and client.dll), signed ordering at client.dll:0x6eb7bb
// "class": the container name stored in client.dll (0xe4d8a0) is CUtlMap<class ParticleIndex_t, ...>
class ParticleIndex_t {
public:
    // src: schema class ops server.dll:0x449f20 (lerpdata_t): the inline constructor stores -1 to m_nFXIndex after the
    //      quaternion member, i.e. the index has a user-provided default constructor (so4 REQUEST 2026-11-29)
    ParticleIndex_t() : m_Data(0xffffffff) {}
    ParticleIndex_t(uint32_t nData) : m_Data(nData) {}
    bool operator<(const ParticleIndex_t& other) const { return static_cast<int32_t>(m_Data) < static_cast<int32_t>(other.m_Data); }
    uint32_t m_Data; // +0x00 src: schema
};
static_assert(sizeof(ParticleIndex_t) == 4, "ParticleIndex_t size");
