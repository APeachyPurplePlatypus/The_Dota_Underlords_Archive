#pragma once
#include <stdint.h>

#include "tier1_containers.h" // CUtlVectorRaw

// ---- ragdoll_t (schema server.dll.json: sizeof 0x38, 4 fields) ----
struct ragdoll_t {
    CUtlVectorRaw list;      // +0x00 (24 B)
    CUtlVectorRaw boneIndex; // +0x18 (24 B)
    bool allowStretch;       // +0x30
    uint8_t unused[7];       // +0x31
};
static_assert(sizeof(ragdoll_t) == 0x38, "ragdoll_t size");
