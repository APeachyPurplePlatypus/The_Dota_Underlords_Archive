// src: str "InputActivate" (data description of CProjectedDecal, server.dll:0x7958b0); public SDK server/decals.cpp
#include "source2/server_projected_decal.h"
#include "source2/entity_io.h"

// server.dll:0x795db0 (36 B)
void CProjectedDecal::InputActivate(inputdata_t& inputdata) {
    TriggerDecal(static_cast<CBaseEntity*>(inputdata.pActivator), static_cast<CBaseEntity*>(inputdata.pCaller), 1, 0.0f); // 1: USE_ON
}
