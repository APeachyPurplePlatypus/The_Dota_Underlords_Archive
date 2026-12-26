#pragma once
// src: RTTI (.?AVCProjectedDecal@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CProjectedDecal 0x448 [2 fields: m_nTexture +0x440, m_flDistance +0x444], base CPointEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CProjectedDecal header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

void Server_ProjectedDecalThinkThunk();   // src: server.dll:0x095180

struct inputdata_t; // entity_io.h

// ---- CProjectedDecal (schema server.dll.json: sizeof 0x448, 2 fields, base CPointEntity 0x440) ----
class CProjectedDecal : public CPointEntity {
public:
    void ProjectDecal(); // src: server.dll:0x795f70
    void Activate(int nActivateType) override; // slot 9; server.dll:0x795d50 (85 B)
    void InputActivate(inputdata_t& inputdata); // src: server.dll:0x795db0 (data description name)
    void TriggerDecal(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // src: server.dll:0x795de0 (data description name)

    int32_t m_nTexture;  // +0x440
    float m_flDistance;  // +0x444
};
static_assert(offsetof(CProjectedDecal, m_nTexture) == 0x440, "CProjectedDecal::m_nTexture");
static_assert(offsetof(CProjectedDecal, m_flDistance) == 0x444, "CProjectedDecal::m_flDistance");
static_assert(sizeof(CProjectedDecal) == 0x448, "CProjectedDecal size");
