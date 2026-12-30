#pragma once
// A sound, particle effect or entity that an animation started, kept until its tag ends or the entity goes away.
// src: client.dll:0x5ea1f0 (stops them), 0x5e8fb2 (makes one). guess: every name
#include "entityindex.h"
#include "particle_effect_reference_inlines.h"
#include "snd_op_event_guid.h"

struct TaggedAnimEffect_t {
    enum { TAG_OF_PARTICLE_ANIM_TAG = INT32_MIN }; // client.dll:0x5e9080

    SndOpEventGuid_t m_hSound = {0, -1}; // +0x00
    CUtlReference<CNewParticleEffect> m_hParticles; // +0x08
    CEntityIndex m_nEntityIndex;                    // +0x28
    int m_nTag = -1;                                // +0x2c
    bool m_bStopInstantly = false;                  // +0x30
    TaggedAnimEffect_t* m_pNext = nullptr;          // +0x38
};
static_assert(sizeof(TaggedAnimEffect_t) == 0x40, "TaggedAnimEffect_t size");
