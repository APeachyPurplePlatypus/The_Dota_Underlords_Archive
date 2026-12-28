#pragma once
// src: RTTI .?AVCSkyboxReference@@ (server.dll); schema work/schemas/server.dll.json (sizeof 0x448, base CBaseEntity 0x440).
// Private copies of the class still stand in 0x94b490_CSkyboxReference_Spawn.cpp, 0x081980_CSkyboxReference_DataDesc.cpp and, as
// CSkyboxReferenceOps, in server_engine_entity_ops.h; they move here when those sources are touched next.
#include <stddef.h>

#include "source2/sky_camera_g13.h"

class CSkyboxReference : public CBaseEntity {
public:
    CSkyCamera* GetSkyCamera(); // server.dll:0x94b600; guess: name

    uint32_t m_worldGroupId;    // +0x440 src: schema
    CEntityHandle m_hSkyCamera; // +0x444 src: schema
};
static_assert(offsetof(CSkyboxReference, m_worldGroupId) == 0x440, "CSkyboxReference::m_worldGroupId");
static_assert(sizeof(CSkyboxReference) == 0x448, "CSkyboxReference size");
