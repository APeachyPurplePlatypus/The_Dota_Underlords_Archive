#pragma once
// src: server.dll:0x753420..0x753546 (7ch, 294 B) / client.dll:0x7107a0..0x7108c6 (7ch, 294 B)
//      (pooled uint16 handle release clearing refcount slot and pushing freed index onto CUtlVector<uint32_t>).
// Reconstructed Source 2 header: pooled_handle_release.h
// (reads frozen source2/tier1/utlvector.h read-only).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern uint32_t* g_pHandleRefCounts;
extern CUtlVector<uint32_t> g_vecFreeHandleIds;

void ReleasePooledHandle(void* pPool, uint16_t nHandle);
