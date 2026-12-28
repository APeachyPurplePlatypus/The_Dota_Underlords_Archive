// src: server.dll:0x6ea740 / client.dll:0x5e0560 (648 B x2 = 1,296 B, CUtlVector<PropBreakableQueueBatch_t>::InsertMultipleBefore);
//      called by server.dll:0x6e6fc0 (prop breakable spawn queue) and client.dll:0x5de620.
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/color.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib/transform_simd.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"
#include "source2/tier1/utlvector.h"

// src: public Source SDK props_shared.h breakmodel_t; 0x60-byte 16-byte-aligned KV3-parsed record verified in
//      server.dll:0x710e60 (KV3 keys "offset", "piece_name", "model"/"ragdoll", "placementbone"/"placementattachment",
//      "fadetime", "fademindist", "collision_group_override", "random_spawn_chance", "is_essential_piece", "name_mode")
//      and server.dll:0x6e6340 (CopyBreakModelSettings reads +0x3c/+0x40).
struct breakmodel_t {
    CTransform m_Offset;               // +0x00 ("offset"; gives natural 16-byte alignment)
    const char* m_pszPieceName;        // +0x20 ("piece_name")
    const char* m_pszModelName;        // +0x28 ("model" / "ragdoll")
    const char* m_pszPlacementName;    // +0x30 ("placementbone" / "placementattachment")
    float m_flFadeTime;                // +0x38 ("fadetime")
    float m_flFadeMinDist;             // +0x3c ("fademindist")
    float m_flFadeMaxDist;             // +0x40 (server.dll:0x6e6340)
    int32_t m_nCollisionGroupOverride; // +0x44 ("collision_group_override")
    int32_t m_nHealth;                 // +0x48 (init -1 in 0x710e60; guess: name)
    bool m_bRagdoll;                   // +0x4c (ragdoll flag)
    bool m_bUseBone;                   // +0x4d (useBone flag)
    float m_flRandomSpawnChance;       // +0x50 ("random_spawn_chance")
    bool m_bIsEssentialPiece;          // +0x54 ("is_essential_piece")
    int32_t m_nNameMode;               // +0x58 ("name_mode")
};
static_assert(offsetof(breakmodel_t, m_pszPieceName) == 0x20, "breakmodel_t::m_pszPieceName");
static_assert(offsetof(breakmodel_t, m_flFadeMinDist) == 0x3c, "breakmodel_t::m_flFadeMinDist");
static_assert(offsetof(breakmodel_t, m_flRandomSpawnChance) == 0x50, "breakmodel_t::m_flRandomSpawnChance");
static_assert(offsetof(breakmodel_t, m_nNameMode) == 0x58, "breakmodel_t::m_nNameMode");
static_assert(sizeof(breakmodel_t) == 0x60, "breakmodel_t size");
static_assert(alignof(breakmodel_t) == 0x10, "breakmodel_t align");

// guess: type and member names; 0x40-byte breakable piece queue entry verified field-by-field in server.dll:0x6e7254..0x6e7308
struct BreakablePieceQueueSlot_t {
    Vector m_vecOrigin;        // +0x00 (init g_vec3_origin 0x12557a0; written at 0x6e732b)
    Vector m_vecAngles;        // +0x0c (copied from piece desc +0x58..+0x60 at 0x6e72f3..0x6e7308)
    void* m_pOwner;            // +0x18 (0x6e72d9)
    void* m_pBreakModel;       // +0x20 (0x6e72d5)
    void* m_pParams;           // +0x28 (0x6e72cc)
    void* m_pContext;          // +0x30 (0x6e72e3)
    int32_t m_nPieceIndex;     // +0x38 (init -1, set from [rdi+0x550] at 0x6e72ec)
    int32_t m_nGroupIndex;     // +0x3c (init -1, set from r13d at 0x6e72ef)
};
static_assert(offsetof(BreakablePieceQueueSlot_t, m_vecAngles) == 0x0c, "BreakablePieceQueueSlot_t::m_vecAngles");
static_assert(offsetof(BreakablePieceQueueSlot_t, m_pOwner) == 0x18, "BreakablePieceQueueSlot_t::m_pOwner");
static_assert(offsetof(BreakablePieceQueueSlot_t, m_nPieceIndex) == 0x38, "BreakablePieceQueueSlot_t::m_nPieceIndex");
static_assert(sizeof(BreakablePieceQueueSlot_t) == 0x40, "BreakablePieceQueueSlot_t size");
static_assert(alignof(BreakablePieceQueueSlot_t) == 0x08, "BreakablePieceQueueSlot_t align");

// guess: type and member names; 0x560-byte batch entry constructed by server.dll:0x6ea870..0x6ea915
struct PropBreakableQueueBatch_t {
    CUtlVectorKV3<breakmodel_t, CUtlMemoryFixedGrowableKV3<breakmodel_t, 8>> m_BreakModels; // +0x000..+0x320
    CUtlVectorKV3<BreakablePieceQueueSlot_t, CUtlMemoryFixedGrowableKV3<BreakablePieceQueueSlot_t, 8>> m_Pieces; // +0x320..+0x538
    void* m_pOwner = nullptr;     // +0x538
    void* m_pContext = nullptr;   // +0x540
    void* m_pSpawnData = nullptr; // +0x548
    int32_t m_nCreatedCount;      // +0x550 (zeroed by ProcessQueue at server.dll:0x6e5b8d; natural 16B tail padding to 0x560)
};
static_assert(offsetof(PropBreakableQueueBatch_t, m_Pieces) == 0x320, "PropBreakableQueueBatch_t::m_Pieces");
static_assert(offsetof(PropBreakableQueueBatch_t, m_pOwner) == 0x538, "PropBreakableQueueBatch_t::m_pOwner");
static_assert(offsetof(PropBreakableQueueBatch_t, m_nCreatedCount) == 0x550, "PropBreakableQueueBatch_t::m_nCreatedCount");
static_assert(sizeof(PropBreakableQueueBatch_t) == 0x560, "PropBreakableQueueBatch_t size");

template int CUtlVector<PropBreakableQueueBatch_t>::InsertMultipleBefore(int, int);
