#pragma once
// src: schema lerpdata_t (server.dll class binding 0x116eb80, sizeof 0x34, 7 fields);
//      str "ParticleIndex_t"; schema class ops server.dll:0x449f20 (inline constructor: invalid handle, zero move type
//      and start time, vec3_origin, quat_identity, particle index -1, sound guid {0, -1}).
//      Public SDK game/server/triggers.cpp `struct lerpdata_t` (CTriggerLerpObject / point_lerp bookkeeping).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"          // Vector, CHandle, vec3_origin
#include "predictioncopy.h"           // Quaternion
#include "server_dac_particlemgr.h"   // ParticleIndex_t
#include "snd_op_event_guid.h"        // SndOpEventGuid_t

class ISchemaSystemTypeScope; // schemasystem/schemasystem.h

extern Quaternion quat_identity; // src: server.dll:0x1134be0

struct lerpdata_t {
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x449f20 (op 0)

    CHandle<CBaseEntity> m_hEnt;                  // +0x00
    uint8_t m_MoveType = 0;                       // +0x04 (MoveType_t)
    float m_flStartTime = 0.0f;                   // +0x08
    Vector m_vecStartOrigin = vec3_origin;        // +0x0c
    Quaternion m_qStartRot = quat_identity;       // +0x18
    ParticleIndex_t m_nFXIndex;  // +0x28
    SndOpEventGuid_t m_nSound = { 0, -1 };        // +0x2c
};
static_assert(offsetof(lerpdata_t, m_qStartRot) == 0x18, "lerpdata_t::m_qStartRot");
static_assert(sizeof(lerpdata_t) == 0x34, "lerpdata_t size");
