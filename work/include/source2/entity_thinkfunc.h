#pragma once
// src: schema thinkfunc_t (server.dll / client.dll class bindings, sizeof 0x20): element of
//      CBaseEntity::m_aThinkFunctions / C_BaseEntity::m_aThinkFunctions. Same layout as the private copy in
//      work/src/server.dll/include/w166_base_entity_netvars.h (do not include both in one translation unit).
#include <stddef.h>
#include <stdint.h>
#include "tier1_containers.h" // CUtlStringToken
#include "vscript/hscript.h"

// The vector growth of server.dll:0x434480 / client.dll:0x3024f0 constructs new elements with all five fields zero.
struct thinkfunc_t {
    void* m_pfnThink = nullptr;      // +0x00 guess: not in the schema; position of Source thinkfunc_t::m_pfnThink
    HSCRIPT m_hFn = nullptr;          // +0x08 src: schema (HSCRIPT)
    CUtlStringToken m_nContext;         // +0x10 src: schema (CUtlStringToken: hash of the context name)
    int32_t m_nNextThinkTick = 0;    // +0x14 src: schema
    int32_t m_nLastThinkTick = 0;    // +0x18 src: schema
};
static_assert(offsetof(thinkfunc_t, m_nContext) == 0x10, "thinkfunc_t::m_nContext");
static_assert(sizeof(thinkfunc_t) == 0x20, "thinkfunc_t size");
