#pragma once
// src: server.dll:0x76daa0..0x76db97 (5ch, 247 B) / client.dll:0x71fd00..0x71fdf7 (5ch, 247 B)
//      (CUtlVectorKV3<CSaveFieldBucket>::Purge(), 3/3 exact-refs on g_pMemAlloc);
//      paired element layout grounded in ctor server.dll:0x76d990 / client.dll:0x71fbf0.
// Reconstructed Source 2 header: saverestore_field_buckets.h
// (reads frozen source2/tier1/kv3.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CSaveFieldBucket {
    int64_t m_nBucketId;                // +0x00 (initialized to 0 in ctor 0x76d990)
    int64_t m_nInvalidHandle;           // +0x08 (initialized to -1 in ctor 0x76d990)
    int64_t m_nBucketFlags;             // +0x10 (initialized to 0 in ctor 0x76d990)
    CUtlVectorKV3<uint64_t> m_vecItems; // +0x18..+0x2f (purged in 0x76daa0; initialized in 0x76d990)
    uint16_t m_nItemFlags;              // +0x30 (initialized to 0 in ctor 0x76d990)
    int32_t m_nFirstItem;               // +0x34 (initialized to 0 in ctor 0x76d990)
    int32_t m_nItemCount;               // +0x38 (initialized to 0 in ctor 0x76d990)
    int32_t m_nMinItemIndex;            // +0x3c (initialized to 0 in ctor 0x76d990)
    int32_t m_nMaxItemIndex;            // +0x40 (initialized to 0 in ctor 0x76d990)
};

static_assert(sizeof(CSaveFieldBucket) == 0x48, "CSaveFieldBucket size mismatch");
static_assert(offsetof(CSaveFieldBucket, m_vecItems) == 0x18, "CSaveFieldBucket::m_vecItems offset mismatch");
static_assert(offsetof(CSaveFieldBucket, m_nItemFlags) == 0x30, "CSaveFieldBucket::m_nItemFlags offset mismatch");
static_assert(offsetof(CSaveFieldBucket, m_nFirstItem) == 0x34, "CSaveFieldBucket::m_nFirstItem offset mismatch");
static_assert(offsetof(CSaveFieldBucket, m_nMaxItemIndex) == 0x40, "CSaveFieldBucket::m_nMaxItemIndex offset mismatch");
